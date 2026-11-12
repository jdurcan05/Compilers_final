%{
#include <cstdio>
#include <cstdlib>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <queue>

#ifdef PHASE_PARSER
    #include "parser_interface.h"
    #include "../shared/ast/node.h"
#endif

#ifdef PHASE_SEMANTIC
    #include "../shared/symboltable/symbol.h"
    #include "../shared/symboltable/symbolTable.h"
#endif

#include "../shared/error/error.h"

extern int yylex(); // Lexer function that returns the next token.
extern FILE *yyin;  // Input file stream used by the lexer.
int yyerror(const char *s); // Error handling function. See the definition at the bottom of this file.

#ifdef PHASE_PARSER
    Node *ast = nullptr;
#endif

#ifdef PHASE_SEMANTIC
    std::queue<Symbol*> symbols;
    SymbolTable symbolTable;
#endif

/**
 * Converts an escaped character into its actual character value.
 * 
 * This function is used when processing escape sequences inside
 * string or character literals. For example, the sequence '\n'
 * is converted into a newline character.
 * 
 * @param c The escaped character following the backslash.
 * @return The decoded character value.
 */
static char decodeEscape(char c) {
    switch (c) {
        case 'n': return '\n';
        case 't': return '\t';
        case 'r': return '\r';
        case 'b': return '\b';
        case 'f': return '\f';
        case '0': return '\0';
        case '\\': return '\\';
        case '"': return '"';
        case '\'': return '\'';
        default: return c;
    }
}

/**
 * Removes surrounding quotes from a string or character literal
 * and decodes any escape sequences inside the literal.
 * 
 * For example, the text "\"hello\\n\"" becomes the string
 * "hello\n" with an actual newline character.
 * 
 * @param text The quoted literal text.
 * @return A decoded std::string without surrounding quotes.
 */
static std::string decodeQuotedLiteral(const char *text) {
    std::string value;
    if (text == nullptr) {
        return value;
    }

    std::size_t length = std::strlen(text);
    std::size_t start = 0;
    std::size_t end = length;

    if (length >= 2 &&
        ((text[0] == '"' && text[length - 1] == '"') ||
         (text[0] == '\'' && text[length - 1] == '\''))) {
        start = 1;
        end = length - 1;
    }

    for (std::size_t i = start; i < end; ++i) {
        if (text[i] == '\\' && i + 1 < end) {
            value.push_back(decodeEscape(text[++i]));
        } else {
            value.push_back(text[i]);
        }
    }

    return value;
}

/**
 * Decodes a character literal and returns its character value.
 * 
 * This function removes surrounding quotes, processes escape
 * sequences, and returns the first decoded character. If the
 * literal is empty, the null character is returned.
 * 
 * @param text The character literal text.
 * @return The decoded character value.
 */
static char decodeCharacterLiteral(const char *text) {
    std::string value = decodeQuotedLiteral(text);
    return value.empty() ? '\0' : value[0];
}

/**
 * Returns whether a node is a valid target for ++ or --.
 *
 * Parenthesized expressions are unwrapped once so constructs like ++(x)
 * and (values[i])-- can be accepted, while computed expressions like
 * ++(x + 1) and (x + 1)++ are rejected.
 *
 * @param node The parsed target node, optionally wrapped in parentheses.
 * @return true when the target is an identifier or array access.
 */
static bool isIncrementDecrementTarget(Node *node) {
    if (node == nullptr) {
        return false;
    }

    Node *target = node;
    if (target->getKind() == "ParenthesizedExpression") {
        const std::vector<Node*>& children = target->getChildren();
        if (children.size() != 1) {
            return false;
        }
        target = children[0];
    }

    return target->getKind() == "Identifier" ||
           target->getKind() == "ArrayAccess";
}


%}

/* Required for tracking token and grammar rule locations in Bison. */
%locations
%define parse.error detailed

%union {
    int ival;
    char *sval;
    double fval;
    class Node *node;
}

/* All declared terminal tokens. */
%token <ival> T_INT_LITERAL
%token <sval> T_ID T_STRING_LITERAL T_CHARACTER_LITERAL
%token <fval> T_DECIMAL_LITERAL

%token T_PLUS T_MINUS T_TIMES T_DIVIDE
%token T_LPAREN T_RPAREN T_LBRACE T_RBRACE T_LBRACKET T_RBRACKET
%token T_SEMICOLON T_COMMA
%token T_ASSIGN T_PLUS_ASSIGN T_MINUS_ASSIGN T_INCREMENT T_DECREMENT
%token T_LESS T_GREATER T_LESS_EQUAL T_GREATER_EQUAL T_EQUAL T_NOT_EQUAL
%token T_NOT T_AND T_OR
%token T_INT T_DOUBLE T_BOOLEAN T_CHARACTER T_VOID T_STRING
%token T_IF T_ELSE T_ELSEIF T_EXIT T_PRINT T_TRUE T_FALSE
%token T_FOR T_WHILE T_CONTINUE T_BREAK T_RETURN

/* Types of non-terminal tokens */
%type <node> program external_list external_decl function_decl
%type <node> type param_list_opt param_list param
%type <node> block statement_list statement
%type <node> declaration init_var init_array declarator declarator_list
%type <node> return_stmt if_stmt elseif_list elseif_clause else_opt while_stmt for_stmt call_stmt
%type <node> for_init_opt for_cond_opt for_update_opt
%type <node> assignment increment_stmt decrement_stmt print_stmt exit_stmt
%type <node> expression expression_list argument_list_opt argument_list primary unary paren_expression
%type <node> opvalue bracket_value cast_expression cast_value

/* Associativity and Precedence (later declaration has higher precedence) */
%left T_OR
%left T_AND
%left T_EQUAL T_NOT_EQUAL
%left T_LESS T_GREATER T_LESS_EQUAL T_GREATER_EQUAL
%left T_PLUS T_MINUS
%left T_TIMES T_DIVIDE
%right T_NOT UMINUS UPLUS

%start program

%%

program: 
    external_list
    {
        ast = new Node("Program", $1, @1.first_line);

        $$ = ast;
    }
    ;

external_list: 
    external_list external_decl{
        $$ = $1;
        $$->addChild($2);
    }
    | empty
    {
        $$ = new Node("ExternalList", 0, @0.first_line);
    }
    ;

external_decl:
    function_decl
    {
        $$ = $1;
    }
    | statement
    {
        Error::semantic("all statements must be inside a function", @1.first_line);
        YYERROR;
    }
    ;

function_decl: 
    type T_ID T_LPAREN param_list_opt T_RPAREN block
    {
        std::string name($2);
        $$ = new Node("FunctionDeclaration", name, @1.first_line);
        $$->addChild($1);
        $$->addChild($4);
        $$->addChild($6);

        #ifdef PHASE_SEMANTIC
            bool duplicate = symbolTable.lookup(name, name, @1.first_line) != nullptr;
            if(!duplicate){
                symbolTable.insertSymbol(name, @1.first_line, new Symbol($1, $$));
                auto params = $$->getChildren()[1]->getChildren();
                for(std::size_t i = 0; i<params.size(); i++){
                    Symbol* param = new Symbol(params[i]->getChildren()[0], params[i]);
                    param->updateScope(name);
                    symbolTable.insertSymbol(name, param);
                }
                while(!symbols.empty()){
                    Symbol* sym = symbols.front();
                    symbols.pop();
                    sym->updateScope(name);
                    if(sym->isArraySymbol() && sym->getArraySize() == 0){
                        std::string symName = sym->getArraySizeSymbolName();
                        const Symbol* symSize = symbolTable.lookup(name, symName, @1.first_line);
                        sym->updateArraySizeSymbol(symSize);
                    }
                    symbolTable.insertSymbol(name, sym);
                }
            }
            else{
                Error::semantic("Function '" + name + "' already exists." , @1.first_line);
                while(!symbols.empty()){
                    delete symbols.front();
                    symbols.pop();
                }
            }
        #endif

        free($2);
    }
    ;

type: 
    T_INT
    {
        $$ = new Node("Type", std::string("int"), @1.first_line);
    }
    | T_DOUBLE    
    {
        $$ = new Node("Type", std::string("double"), @1.first_line);
    }
    | T_BOOLEAN  
    {
        $$ = new Node("Type", std::string("boolean"), @1.first_line);
    } 
    | T_CHARACTER 
    {
        $$ = new Node("Type", std::string("character"), @1.first_line);
    }
    | T_VOID
    {
        $$ = new Node("Type", std::string("void"), @1.first_line);
    }      
    | T_STRING   
    {
        $$ = new Node("Type", std::string("string"), @1.first_line);
    } 
    ;

param_list_opt: 
    param_list
    {
        $$ = $1;
    }
    | empty
    {
        $$ = new Node("ParameterList", @0.first_line);
    }
    ;

param_list:
    param
    {
        $$ = new Node("ParameterList", @1.first_line);
        $$->addChild($1);
    }
    | param_list T_COMMA param
    {
        $$ = $1;
        $$->addChild($3);
    }
    ;

param: 
    type T_ID
    {
        std::string name($2);
        $$ = new Node("Parameter", name, @1.first_line);
        free($2);
        $$->addChild($1);
    }
    ;

block:
    T_LBRACE statement_list T_RBRACE
    {
        $$ = new Node("Block", $2, @1.first_line);
    }
;

statement_list:
    statement_list statement
    {
        $$ = $1;
        $$->addChild($2);
    }
    | empty
    {
        $$ = new Node("StatementList", @0.first_line);
    }
    ;

statement: 
    declaration T_SEMICOLON 
    {
        $$ = $1;
    }
    | assignment T_SEMICOLON
    {
        $$ = $1;
    }
    | increment_stmt T_SEMICOLON
    {
        $$ = $1;
    }
    | decrement_stmt T_SEMICOLON
    {
        $$ = $1;
    }
    | call_stmt T_SEMICOLON
    {
        $$ = $1;
    }
    | paren_expression T_SEMICOLON
    {
        $$ = $1;
    }
    | return_stmt T_SEMICOLON
    {
        $$ = $1;
    }
    | opvalue T_SEMICOLON
    {
        Error::parser("Standalone variable or array access.", @1.first_line);
        YYERROR;
    }
    | if_stmt
    {
        $$ = $1;
    }
    | while_stmt
    {
        $$ = $1;
    }
    | for_stmt
    {
        $$ = $1;
    }
    | print_stmt T_SEMICOLON
    {
        $$ = $1;
    }
    | exit_stmt T_SEMICOLON
    {
        $$ = $1;
    }
    | T_CONTINUE T_SEMICOLON
    {
        $$ = new Node("ContinueStatement", @1.first_line);
    }
    | T_BREAK T_SEMICOLON
    {
        $$ = new Node("BreakStatement", @1.first_line);
    }
    | block
    {
        $$ = $1;
    }
    ;

declaration:
    type declarator_list
    {
        $$ = new Node("Declaration", @1.first_line);
        $$->addChild($1);
        $$->addChild($2);

        #ifdef PHASE_SEMANTIC
            if ($2->getKind() == "DeclaratorList") {
                auto children = $2->getChildren();
                for (std::size_t i = 0; i<children.size(); i++) {
                    symbols.push(new Symbol($1, children[i]));
                }
            }
            else if($2->getKind() == "ArrayDeclarator"){
                symbols.push(new Symbol($1, $2));
            }
        #endif
    }
    ;

declarator_list:
    declarator
    {
        $$ = new Node("DeclaratorList", @1.first_line);
        $$->addChild($1);
    }
    | declarator_list T_COMMA declarator
    {
        $$ = $1;
        $$->addChild($3);
    }
    | T_ID T_LBRACKET bracket_value T_RBRACKET init_array
    {
        std::string name($1);
        $$ = new Node("ArrayDeclarator", name, @1.first_line);
        free($1);
        $$->addChild($3);
        $$->addChild($5);
    }
    ;

declarator:
    T_ID init_var
    {
        std::string name($1);
        $$ = new Node("Declarator", name, @1.first_line);
        free($1);
        $$->addChild($2);
    }
    ;

init_var:
    T_ASSIGN expression
    {
        $$ = new Node("Initializer", $2, @1.first_line);
    }
    | T_ASSIGN cast_expression
    {
        $$ = new Node("Initializer", $2, @1.first_line);
    }
    /* empty is a parsing error, as the compiler does not allow non-initialized variable */
    ;
  
init_array:
    T_ASSIGN T_LBRACE expression_list T_RBRACE
    {
        $$ = $3;
    }
    | empty
    {
        $$ = nullptr;
    }
    ;

expression_list:
    expression
    {
        $$ = new Node("InitializationList", @1.first_line);
        $$->addChild($1);
    }
    | expression_list T_COMMA expression
    {
        $$ = $1;
        $$->addChild($3);
    }
    ;
    
assignment:
    opvalue T_ASSIGN expression
    {
        $$ = new Node("Assignment", $1,$3, @1.first_line);
    }
    | opvalue T_PLUS_ASSIGN expression
    {
        std::string value("+=");
        $$ = new Node("CompoundAssignment", value, @1.first_line);
        $$->addChild($1);
        $$->addChild($3);
    }
    | opvalue T_MINUS_ASSIGN expression
    {
        std::string value("-=");
        $$ = new Node("CompoundAssignment", value, @1.first_line);
        $$->addChild($1);
        $$->addChild($3);
    }
    ;

return_stmt:
    T_RETURN expression
    {
        $$ = new Node("ReturnStatement", $2, @1.first_line);
    }
    | T_RETURN
    {
        $$ = new Node("ReturnStatement", @1.first_line);
    }
    ;

print_stmt:
    T_PRINT T_LPAREN argument_list_opt T_RPAREN
    {
        $$ = new Node("PrintStatement", $3, @1.first_line);
    }
    ;

exit_stmt:
    T_EXIT T_LPAREN argument_list_opt T_RPAREN
    {
        if($3->getChildren().size() >1){
            Error::parser("Can not have more than 1 argument", @1.first_line);
            YYERROR;
        }
        else{
            $$ = new Node("ExitStatement", $3, @1.first_line);
        }
    }
    ;

if_stmt:
    T_IF T_LPAREN expression T_RPAREN block elseif_list else_opt
    {
        $$ = new Node("IfStatement", $3, $5, @1.first_line);
        if($6){
            $$->addChild($6);
        }
        if($7){
            $$->addChild($7);
        }
    }
    ;
    
elseif_list:
    elseif_list elseif_clause
    {
        if($1 == nullptr){
            $$ = new Node("ElseIfList", @1.first_line);
        }
        else{
            $$ = $1;
        }
        $$->addChild($2);
    }
    | empty
    {
        $$ = nullptr;
    }
    ;

elseif_clause:
    T_ELSEIF T_LPAREN expression T_RPAREN block
    {
        $$ = new Node("ElseIfClause", $3, $5, @1.first_line);
    }
    ;

else_opt:
    T_ELSE block
    {
        $$ = new Node("ElseClause", $2, @1.first_line);
    }
    | empty
    {
        $$ = nullptr;
    }
    ;

while_stmt:
    T_WHILE T_LPAREN expression T_RPAREN block
    {
        $$ = new Node("WhileStatement", $3, $5, @1.first_line);
    }
    ;

for_stmt: 
    T_FOR T_LPAREN for_init_opt T_SEMICOLON for_cond_opt T_SEMICOLON for_update_opt T_RPAREN block
    {
        $$ = new Node("ForStatement",$3, $5, $7, @1.first_line);
        $$->addChild($9);
    }
    ;

for_init_opt: 
    declaration
    {
        $$ = new Node("ForInit", $1, @1.first_line);
    }
    | assignment
    {
        $$ = new Node("ForInit", $1, @1.first_line);
    }
    | increment_stmt
    {
        $$ = new Node("ForInit", $1, @1.first_line);
    }
    | decrement_stmt
    {
        $$ = new Node("ForInit", $1, @1.first_line);
    }
    | expression
    {
        $$ = new Node("ForInit", $1, @1.first_line);
    }
    | empty
    {
        $$ = new Node("ForInit", @0.first_line);
    }
    ;

for_cond_opt:
    expression
    {
        $$ = new Node("ForCondition", $1, @1.first_line);
    }
    | empty
    {
        $$ = new Node("ForCondition", @0.first_line);
    }
    ;

for_update_opt:
    assignment
    {
        $$ = new Node("ForUpdate", $1, @1.first_line);
    }
    | increment_stmt
    {
        $$ = new Node("ForUpdate", $1, @1.first_line);
    }
    | decrement_stmt
    {
        $$ = new Node("ForUpdate", $1, @1.first_line);
    }
    | expression
    {
        $$ = new Node("ForUpdate", $1, @1.first_line);
    }
    | empty 
    {
        $$ = new Node("ForUpdate", @0.first_line);
    }
    ;

call_stmt:
    T_ID T_LPAREN argument_list_opt T_RPAREN
    {
        $$ = new Node("CallStatement", @1.first_line);
        std::string name($1);
        $$->addChild(new Node("Identifier", name, @1.first_line));
        free($1);
        $$->addChild($3); 
    }
    ;

increment_stmt:
    T_INCREMENT opvalue
    {
        $$ = new Node("PreIncrement", std::string("++"), @1.first_line);
        $$->addChild($2);
    }
    | opvalue T_INCREMENT
    {
        $$ = new Node("PostIncrement", std::string("++"), @1.first_line);
        $$->addChild($1);
    }
    | T_INCREMENT paren_expression
    {
        if(!isIncrementDecrementTarget($2)){
            Error::parser("Invalid Increment target", @1.first_line);
            YYERROR;
        }
        $$ = new Node("PreIncrement", std::string("++"), @1.first_line);
        $$->addChild($2); 
    }
    | paren_expression T_INCREMENT
    {
        if(!isIncrementDecrementTarget($1)){
            Error::parser("Invalid Increment target", @1.first_line);
            YYERROR;
        }
        $$ = new Node("PostIncrement", std::string("++"), @1.first_line);
        $$->addChild($1); 
    }
    | T_LPAREN T_INCREMENT opvalue T_RPAREN
    {
        $$ = new Node("PreIncrement", std::string("++"), @1.first_line);
        $$->addChild($3);
    }
    | T_LPAREN opvalue T_INCREMENT T_RPAREN
    {
        $$ = new Node("PostIncrement", std::string("++"), @1.first_line);
        $$->addChild($2);
    }
    ;

decrement_stmt:
    T_DECREMENT opvalue
    {
        $$ = new Node("PreDecrement", std::string("--"), @1.first_line);
        $$->addChild($2);
    }
    | opvalue T_DECREMENT
    {
        $$ = new Node("PostDecrement", std::string("--"), @1.first_line);
        $$->addChild($1);
    }
    |T_DECREMENT paren_expression
    {
        if(!isIncrementDecrementTarget($2)){
            Error::parser("Invalid Decrement target", @1.first_line);
            YYERROR;
        }
        $$ = new Node("PreDecrement", std::string("--"), @1.first_line);
        $$->addChild($2); 
    }
    | paren_expression T_DECREMENT
    {
        if(!isIncrementDecrementTarget($1)){
            Error::parser("Invalid Decrement target", @1.first_line);
            YYERROR;
        }
        $$ = new Node("PostDecrement", std::string("--"), @1.first_line);
        $$->addChild($1); 
    }
    | T_LPAREN T_DECREMENT opvalue T_RPAREN
    {
        $$ = new Node("PreDecrement", std::string("--"), @1.first_line);
        $$->addChild($3);
    }
    | T_LPAREN opvalue T_DECREMENT T_RPAREN
    {
        $$ = new Node("PostDecrement", std::string("--"), @1.first_line);
        $$->addChild($2);
    }
    ;

opvalue:
    T_ID
    {
        std::string name($1);
        $$ = new Node("Identifier", name, @1.first_line);
        free($1);
    }
    | T_ID T_LBRACKET bracket_value T_RBRACKET
    {
        $$ = new Node("ArrayAccess", @1.first_line);
        std::string name($1);
        $$->addChild(new Node("Identifier", name, @1.first_line));
        $$->addChild($3);
        free($1);
    }
  ;

bracket_value:
    T_ID
    {
        std::string name($1);
        $$ = new Node("Identifier", name, @1.first_line);
        free($1);
    }
    | T_INT_LITERAL
    {
        $$ = new Node("IntLiteral", $1, @1.first_line);
    }
    ;

paren_expression:
    T_LPAREN expression T_RPAREN
    {
        $$ = new Node("ParenthesizedExpression", $2, @1.first_line);
    }
    | T_LPAREN assignment T_RPAREN
    {
        $$ = $2;
    }
    ;

expression: 
    expression T_OR expression
    {
        $$ = new Node("BinaryOp", std::string("||"),@1.first_line);
        $$->addChild($1);
        $$->addChild($3);
    }
    | expression T_AND expression
    {
        $$ = new Node("BinaryOp", std::string("&&"),@1.first_line);
        $$->addChild($1);
        $$->addChild($3);
    }
    | expression T_EQUAL expression
    {
        $$ = new Node("BinaryOp", std::string("=="),@1.first_line);
        $$->addChild($1);
        $$->addChild($3);
    }
    | expression T_NOT_EQUAL expression
    {
        $$ = new Node("BinaryOp", std::string("!="),@1.first_line);
        $$->addChild($1);
        $$->addChild($3);
    }
    | expression T_LESS expression
    {
        $$ = new Node("BinaryOp", std::string("<"),@1.first_line);
        $$->addChild($1);
        $$->addChild($3);
    }
    | expression T_GREATER expression
    {
        $$ = new Node("BinaryOp", std::string(">"),@1.first_line);
        $$->addChild($1);
        $$->addChild($3);
    }
    | expression T_LESS_EQUAL expression
    {
        $$ = new Node("BinaryOp", std::string("<="),@1.first_line);
        $$->addChild($1);
        $$->addChild($3);
    }
    | expression T_GREATER_EQUAL expression
    {
        $$ = new Node("BinaryOp", std::string(">="),@1.first_line);
        $$->addChild($1);
        $$->addChild($3);
    }
    | expression T_PLUS expression
    {
        $$ = new Node("BinaryOp", std::string("+"),@1.first_line);
        $$->addChild($1);
        $$->addChild($3);
    }
    | expression T_MINUS expression
    {
        $$ = new Node("BinaryOp", std::string("-"),@1.first_line);
        $$->addChild($1);
        $$->addChild($3);
    }
    | expression T_TIMES expression
    {
        $$ = new Node("BinaryOp", std::string("*"),@1.first_line);
        $$->addChild($1);
        $$->addChild($3);
    }
    | expression T_DIVIDE expression
    {
        $$ = new Node("BinaryOp", std::string("/"), @1.first_line);
        $$->addChild($1);
        $$->addChild($3);
    }
    | unary
    {
        $$ = $1;
    }
    | call_stmt
    {
        $$ = $1;
    }
    ;

cast_expression:
    T_LPAREN type T_RPAREN cast_value
    {
        $$ = new Node("CastExpression", @1.first_line);
        $$->addChild($2);
        $$->addChild($4);
    }
    ;

cast_value:
    T_ID
    {
        std::string id($1);
        $$ = new Node("Identifier", id, @1.first_line);
        free($1);
    }
    | T_INT_LITERAL
    {
        $$ = new Node("IntLiteral", $1, @1.first_line);
    }
    | T_DECIMAL_LITERAL
    {
        $$ = new Node("DecimalLiteral", $1, @1.first_line);
    }
    | T_CHARACTER_LITERAL
    {
        char value = decodeCharacterLiteral($1);
        $$ = new Node("CharacterLiteral", value, @1.first_line);
        free($1);
    }
    ;

unary:
    T_NOT unary
    {
        $$ = new Node("UnaryOp", std::string("!"), @1.first_line);
        $$->addChild($2);
    }
    | T_MINUS unary %prec UMINUS
    {
        $$ = new Node("UnaryOp", std::string("-"), @1.first_line);
        $$->addChild($2);
    }
    | T_PLUS unary %prec UPLUS
    {
        $$ = new Node("UnaryOp", std::string("+"), @1.first_line);
        $$->addChild($2);
    }
    | primary
    {
        $$ = $1;
    }
    ;

primary:
    opvalue 
    {
        $$ = $1;
    }
    | T_INT_LITERAL
    {
        $$ = new Node("IntLiteral", $1, @1.first_line);
    }
    | T_DECIMAL_LITERAL
    {
        $$ = new Node("DecimalLiteral", $1, @1.first_line);
    }
    | T_STRING_LITERAL
    {
        std::string value = decodeQuotedLiteral($1);
        $$ = new Node("StringLiteral", value, @1.first_line);
        free($1);
    }
    | T_CHARACTER_LITERAL
    {
        char value = decodeCharacterLiteral($1);
        $$ = new Node("CharacterLiteral", value, @1.first_line);
        free($1);
    }
    | T_TRUE
    {
        $$ = new Node("BooleanLiteral", true, @1.first_line);
    }
    | T_FALSE
    {
        $$ = new Node("BooleanLiteral", false, @1.first_line);
    }
    | T_LPAREN expression T_RPAREN
    {
        $$ = $2;
    }
    ;

argument_list_opt:
    argument_list
    {
        $$ = $1;
    }
    | empty
    {
        $$ = new Node("ArgumentList", @1.first_line);
    }
    ;

argument_list:
    expression
    {
        $$ = new Node("ArgumentList", @1.first_line);
        $$->addChild($1);
    }
    | argument_list T_COMMA expression
    {
        $$ = $1;
        $$->addChild($3);
    }
    ;

empty:
    ;

%%

int yyerror(const char *s) {
    Error::parser(s, yylloc.first_line);
    return 1;
}
