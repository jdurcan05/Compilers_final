%option noyywrap
%option yylineno

%{
#include <iostream>
#include "tokens.h"

void error() {

    std::cerr << "Lexer error on line " << yylineno
              << ": illegal character '" << yytext << "'\n";
}
%}

/* ---------- Regular definitions ---------- */

DIGIT       [0-9]
DIGITS      {DIGIT}+
LETTER      [A-Za-z_]
ID          {LETTER}({LETTER}|{DIGIT})*
WHITESPACE  [ ]

%%

"int"           { return T_INT; }
"if"            { return T_IF; }
{DIGITS}        { return T_INT_LITERAL; }
"+"             { return T_PLUS; }
"-"             { return T_MINUS; }
"*"             { return T_TIMES; }
"/"             { return T_DIVIDE; }
"("             { return T_LPAREN; }
")"             { return T_RPAREN; }
"{"             { return T_LBRACE; }
"}"             { return T_RBRACE; }
";"             { return T_SEMICOLON; }
","             { return T_COMMA; }
"="             { return T_ASSIGN; }
"<"             { return T_LESS; }
">"             { return T_GREATER; }
"<="             { return T_LESS_EQUAL; }
">="             { return T_GREATER_EQUAL; }
"=="             { return T_EQUAL; }
"!="            {return T_NOT_EQUAL; }
"else"          {return T_ELSE; }
"while"         {return T_WHILE; }
"return"        {return T_RETURN; }
{ID}            { return T_ID; }


    /* Whitespace */
{WHITESPACE}    ; /* Ignore */
\n              ; /* Ignore */
\t              ; 
\r              ;

    /* Single-line comments */
"//"[^\n]*      ; /* Ignore */

    /* Invalid input */
. { error(); }

%%
