%{
#include <string>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#include "../parser/parser.tab.h"
#include "../shared/error/error.h"

static char *copyText(const char *text) {
    const size_t length = strlen(text) + 1;
    char *copy = static_cast<char *>(malloc(length));
    if (copy == nullptr) {
        fputs("Lexer error: unable to allocate token value\n", stderr);
        exit(EXIT_FAILURE);
    }
    memcpy(copy, text, length);
    return copy;
}


void error(){
    std::string message = std::string("illegal character '") + yytext + "'";
    Error::lexer(
        message, 
        yylineno);
}

#define YY_USER_ACTION \
    yylloc.first_line = yylineno; \
    yylloc.last_line = yylineno; \
    yylloc.first_column = 0; \
    yylloc.last_column = 0;
%}

    /* Enable current input line tracker variable. Flex automatically increments */
    /* yylineno every time the scanner matches a newline character (\n). */
%option yylineno

DIGIT       [0-9]
DIGITS      {DIGIT}+
LETTER      [A-Za-z_]
LETTERS     {LETTER}+
ID          {LETTER}({LETTER}|{DIGIT})*
WHITESPACE  [ ]
/*Please make actual backslash logic and not just ORs*/
CHARACTER   \'((\\?[^\']?|\\'))\'
STRING      \"([^(\"|\n)]*|\\\"|\\\\)*\"
DECIMAL     {DIGITS}+"."{DIGITS}+

/*Too Fly */
/*DECIMAL     {DIGITS}"."{DIGITS}*|{DIGITS}*"."{DIGITS} 
CHARACTER   \'([^\']?|"\\n"|"\\t"|"\\\'"|"\\\\")\'
*/

%%
    /* Whitespace */
[ \t\n]+         ;

    /* Comments */
"#{"([^}]|"}"[^#])*"}#"   ;
"#"[^\n]*      ; /* Ignore */

    /* Compound operators */
"+="        { return T_PLUS_ASSIGN; }
"-="        { return T_MINUS_ASSIGN; }
"++"        { return T_INCREMENT; }
"--"        { return T_DECREMENT; }
"&&"        { return T_AND; }
"||"        { return T_OR; }
"!"         { return T_NOT; }

    /* Arithmetic operators */
"+"     { return T_PLUS; }
"-"     { return T_MINUS; }
"*"     { return T_TIMES; }
"/"     { return T_DIVIDE; }

    /* Delimiters */
";"     { return T_SEMICOLON; }
","     { return T_COMMA; }

    /* Assignment and comparison operators */
"<"             { return T_LESS; }
">"             { return T_GREATER; }
"<="            { return T_LESS_EQUAL; }
">="            { return T_GREATER_EQUAL; }
"=="            { return T_EQUAL; }
"!="            { return T_NOT_EQUAL; }
"="             { return T_ASSIGN; }

    /* Types */
"int"       { return T_INT; }
"double"    { return T_DOUBLE; }
"boolean"   { return T_BOOLEAN; } 
"character"      { return T_CHARACTER; }
"string"    { return T_STRING; }
"void"      { return T_VOID; }

    /* Control flow and built-ins */
"("             { return T_LPAREN; }
")"             { return T_RPAREN; }
"{"             { return T_LBRACE; }
"}"             { return T_RBRACE; }
"["             { return T_LBRACKET; }
"]"             { return T_RBRACKET; }

    /* Identifiers */
"if"        { return T_IF; }
"else"      { return T_ELSE; }
"elseif"   { return T_ELSEIF; }
"exit"      { return T_EXIT; }
"print"     { return T_PRINT; }
"true"      { return T_TRUE; }
"false"     { return T_FALSE; }
"for"       { return T_FOR; }
"while"     { return T_WHILE; }
"continue"  { return T_CONTINUE; }
"break"     { return T_BREAK; }
"return"    { return T_RETURN; }

    /* Literals */
{DECIMAL}       { yylval.fval = atof(yytext); return T_DECIMAL_LITERAL; }
{DIGITS}        { yylval.ival = atoi(yytext); return T_INT_LITERAL; }
{CHARACTER}     { yylval.sval = copyText(yytext); return T_CHARACTER_LITERAL; }
{STRING}        { yylval.sval = copyText(yytext); return T_STRING_LITERAL; }
{ID}            { yylval.sval = copyText(yytext); return T_ID; }
    /* Invalid input */
. { error(); }

%%

int yywrap() { return 1; }