/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_PARSER_PARSER_TAB_H_INCLUDED
# define YY_YY_PARSER_PARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    T_INT_LITERAL = 258,           /* T_INT_LITERAL  */
    T_ID = 259,                    /* T_ID  */
    T_STRING_LITERAL = 260,        /* T_STRING_LITERAL  */
    T_CHARACTER_LITERAL = 261,     /* T_CHARACTER_LITERAL  */
    T_DECIMAL_LITERAL = 262,       /* T_DECIMAL_LITERAL  */
    T_PLUS = 263,                  /* T_PLUS  */
    T_MINUS = 264,                 /* T_MINUS  */
    T_TIMES = 265,                 /* T_TIMES  */
    T_DIVIDE = 266,                /* T_DIVIDE  */
    T_LPAREN = 267,                /* T_LPAREN  */
    T_RPAREN = 268,                /* T_RPAREN  */
    T_LBRACE = 269,                /* T_LBRACE  */
    T_RBRACE = 270,                /* T_RBRACE  */
    T_LBRACKET = 271,              /* T_LBRACKET  */
    T_RBRACKET = 272,              /* T_RBRACKET  */
    T_SEMICOLON = 273,             /* T_SEMICOLON  */
    T_COMMA = 274,                 /* T_COMMA  */
    T_ASSIGN = 275,                /* T_ASSIGN  */
    T_PLUS_ASSIGN = 276,           /* T_PLUS_ASSIGN  */
    T_MINUS_ASSIGN = 277,          /* T_MINUS_ASSIGN  */
    T_INCREMENT = 278,             /* T_INCREMENT  */
    T_DECREMENT = 279,             /* T_DECREMENT  */
    T_LESS = 280,                  /* T_LESS  */
    T_GREATER = 281,               /* T_GREATER  */
    T_LESS_EQUAL = 282,            /* T_LESS_EQUAL  */
    T_GREATER_EQUAL = 283,         /* T_GREATER_EQUAL  */
    T_EQUAL = 284,                 /* T_EQUAL  */
    T_NOT_EQUAL = 285,             /* T_NOT_EQUAL  */
    T_NOT = 286,                   /* T_NOT  */
    T_AND = 287,                   /* T_AND  */
    T_OR = 288,                    /* T_OR  */
    T_INT = 289,                   /* T_INT  */
    T_DOUBLE = 290,                /* T_DOUBLE  */
    T_BOOLEAN = 291,               /* T_BOOLEAN  */
    T_CHARACTER = 292,             /* T_CHARACTER  */
    T_VOID = 293,                  /* T_VOID  */
    T_STRING = 294,                /* T_STRING  */
    T_IF = 295,                    /* T_IF  */
    T_ELSE = 296,                  /* T_ELSE  */
    T_ELSEIF = 297,                /* T_ELSEIF  */
    T_EXIT = 298,                  /* T_EXIT  */
    T_PRINT = 299,                 /* T_PRINT  */
    T_TRUE = 300,                  /* T_TRUE  */
    T_FALSE = 301,                 /* T_FALSE  */
    T_FOR = 302,                   /* T_FOR  */
    T_WHILE = 303,                 /* T_WHILE  */
    T_CONTINUE = 304,              /* T_CONTINUE  */
    T_BREAK = 305,                 /* T_BREAK  */
    T_RETURN = 306,                /* T_RETURN  */
    UMINUS = 307,                  /* UMINUS  */
    UPLUS = 308                    /* UPLUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 150 "../parser/parser.y"

    int ival;
    char *sval;
    double fval;
    class Node *node;

#line 124 "../parser/parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif

/* Location type.  */
#if ! defined YYLTYPE && ! defined YYLTYPE_IS_DECLARED
typedef struct YYLTYPE YYLTYPE;
struct YYLTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
};
# define YYLTYPE_IS_DECLARED 1
# define YYLTYPE_IS_TRIVIAL 1
#endif


extern YYSTYPE yylval;
extern YYLTYPE yylloc;

int yyparse (void);


#endif /* !YY_YY_PARSER_PARSER_TAB_H_INCLUDED  */
