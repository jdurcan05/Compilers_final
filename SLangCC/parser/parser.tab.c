/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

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

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "../parser/parser.y"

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



#line 216 "../parser/parser.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_T_INT_LITERAL = 3,              /* T_INT_LITERAL  */
  YYSYMBOL_T_ID = 4,                       /* T_ID  */
  YYSYMBOL_T_STRING_LITERAL = 5,           /* T_STRING_LITERAL  */
  YYSYMBOL_T_CHARACTER_LITERAL = 6,        /* T_CHARACTER_LITERAL  */
  YYSYMBOL_T_DECIMAL_LITERAL = 7,          /* T_DECIMAL_LITERAL  */
  YYSYMBOL_T_PLUS = 8,                     /* T_PLUS  */
  YYSYMBOL_T_MINUS = 9,                    /* T_MINUS  */
  YYSYMBOL_T_TIMES = 10,                   /* T_TIMES  */
  YYSYMBOL_T_DIVIDE = 11,                  /* T_DIVIDE  */
  YYSYMBOL_T_LPAREN = 12,                  /* T_LPAREN  */
  YYSYMBOL_T_RPAREN = 13,                  /* T_RPAREN  */
  YYSYMBOL_T_LBRACE = 14,                  /* T_LBRACE  */
  YYSYMBOL_T_RBRACE = 15,                  /* T_RBRACE  */
  YYSYMBOL_T_LBRACKET = 16,                /* T_LBRACKET  */
  YYSYMBOL_T_RBRACKET = 17,                /* T_RBRACKET  */
  YYSYMBOL_T_SEMICOLON = 18,               /* T_SEMICOLON  */
  YYSYMBOL_T_COMMA = 19,                   /* T_COMMA  */
  YYSYMBOL_T_ASSIGN = 20,                  /* T_ASSIGN  */
  YYSYMBOL_T_PLUS_ASSIGN = 21,             /* T_PLUS_ASSIGN  */
  YYSYMBOL_T_MINUS_ASSIGN = 22,            /* T_MINUS_ASSIGN  */
  YYSYMBOL_T_INCREMENT = 23,               /* T_INCREMENT  */
  YYSYMBOL_T_DECREMENT = 24,               /* T_DECREMENT  */
  YYSYMBOL_T_LESS = 25,                    /* T_LESS  */
  YYSYMBOL_T_GREATER = 26,                 /* T_GREATER  */
  YYSYMBOL_T_LESS_EQUAL = 27,              /* T_LESS_EQUAL  */
  YYSYMBOL_T_GREATER_EQUAL = 28,           /* T_GREATER_EQUAL  */
  YYSYMBOL_T_EQUAL = 29,                   /* T_EQUAL  */
  YYSYMBOL_T_NOT_EQUAL = 30,               /* T_NOT_EQUAL  */
  YYSYMBOL_T_NOT = 31,                     /* T_NOT  */
  YYSYMBOL_T_AND = 32,                     /* T_AND  */
  YYSYMBOL_T_OR = 33,                      /* T_OR  */
  YYSYMBOL_T_INT = 34,                     /* T_INT  */
  YYSYMBOL_T_DOUBLE = 35,                  /* T_DOUBLE  */
  YYSYMBOL_T_BOOLEAN = 36,                 /* T_BOOLEAN  */
  YYSYMBOL_T_CHARACTER = 37,               /* T_CHARACTER  */
  YYSYMBOL_T_VOID = 38,                    /* T_VOID  */
  YYSYMBOL_T_STRING = 39,                  /* T_STRING  */
  YYSYMBOL_T_IF = 40,                      /* T_IF  */
  YYSYMBOL_T_ELSE = 41,                    /* T_ELSE  */
  YYSYMBOL_T_ELSEIF = 42,                  /* T_ELSEIF  */
  YYSYMBOL_T_EXIT = 43,                    /* T_EXIT  */
  YYSYMBOL_T_PRINT = 44,                   /* T_PRINT  */
  YYSYMBOL_T_TRUE = 45,                    /* T_TRUE  */
  YYSYMBOL_T_FALSE = 46,                   /* T_FALSE  */
  YYSYMBOL_T_FOR = 47,                     /* T_FOR  */
  YYSYMBOL_T_WHILE = 48,                   /* T_WHILE  */
  YYSYMBOL_T_CONTINUE = 49,                /* T_CONTINUE  */
  YYSYMBOL_T_BREAK = 50,                   /* T_BREAK  */
  YYSYMBOL_T_RETURN = 51,                  /* T_RETURN  */
  YYSYMBOL_UMINUS = 52,                    /* UMINUS  */
  YYSYMBOL_UPLUS = 53,                     /* UPLUS  */
  YYSYMBOL_YYACCEPT = 54,                  /* $accept  */
  YYSYMBOL_program = 55,                   /* program  */
  YYSYMBOL_external_list = 56,             /* external_list  */
  YYSYMBOL_external_decl = 57,             /* external_decl  */
  YYSYMBOL_function_decl = 58,             /* function_decl  */
  YYSYMBOL_type = 59,                      /* type  */
  YYSYMBOL_param_list_opt = 60,            /* param_list_opt  */
  YYSYMBOL_param_list = 61,                /* param_list  */
  YYSYMBOL_param = 62,                     /* param  */
  YYSYMBOL_block = 63,                     /* block  */
  YYSYMBOL_statement_list = 64,            /* statement_list  */
  YYSYMBOL_statement = 65,                 /* statement  */
  YYSYMBOL_declaration = 66,               /* declaration  */
  YYSYMBOL_declarator_list = 67,           /* declarator_list  */
  YYSYMBOL_declarator = 68,                /* declarator  */
  YYSYMBOL_init_var = 69,                  /* init_var  */
  YYSYMBOL_init_array = 70,                /* init_array  */
  YYSYMBOL_expression_list = 71,           /* expression_list  */
  YYSYMBOL_assignment = 72,                /* assignment  */
  YYSYMBOL_return_stmt = 73,               /* return_stmt  */
  YYSYMBOL_print_stmt = 74,                /* print_stmt  */
  YYSYMBOL_exit_stmt = 75,                 /* exit_stmt  */
  YYSYMBOL_if_stmt = 76,                   /* if_stmt  */
  YYSYMBOL_elseif_list = 77,               /* elseif_list  */
  YYSYMBOL_elseif_clause = 78,             /* elseif_clause  */
  YYSYMBOL_else_opt = 79,                  /* else_opt  */
  YYSYMBOL_while_stmt = 80,                /* while_stmt  */
  YYSYMBOL_for_stmt = 81,                  /* for_stmt  */
  YYSYMBOL_for_init_opt = 82,              /* for_init_opt  */
  YYSYMBOL_for_cond_opt = 83,              /* for_cond_opt  */
  YYSYMBOL_for_update_opt = 84,            /* for_update_opt  */
  YYSYMBOL_call_stmt = 85,                 /* call_stmt  */
  YYSYMBOL_increment_stmt = 86,            /* increment_stmt  */
  YYSYMBOL_decrement_stmt = 87,            /* decrement_stmt  */
  YYSYMBOL_opvalue = 88,                   /* opvalue  */
  YYSYMBOL_bracket_value = 89,             /* bracket_value  */
  YYSYMBOL_paren_expression = 90,          /* paren_expression  */
  YYSYMBOL_expression = 91,                /* expression  */
  YYSYMBOL_cast_expression = 92,           /* cast_expression  */
  YYSYMBOL_cast_value = 93,                /* cast_value  */
  YYSYMBOL_unary = 94,                     /* unary  */
  YYSYMBOL_primary = 95,                   /* primary  */
  YYSYMBOL_argument_list_opt = 96,         /* argument_list_opt  */
  YYSYMBOL_argument_list = 97,             /* argument_list  */
  YYSYMBOL_empty = 98                      /* empty  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  4
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   526

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  54
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  45
/* YYNRULES -- Number of rules.  */
#define YYNRULES  131
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  242

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   308


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   197,   197,   206,   210,   217,   221,   229,   273,   277,
     281,   285,   289,   293,   300,   304,   311,   316,   324,   334,
     341,   346,   353,   357,   361,   365,   369,   373,   377,   381,
     386,   390,   394,   398,   402,   406,   410,   414,   421,   442,
     447,   452,   463,   473,   477,   485,   489,   496,   501,   509,
     513,   520,   530,   534,   541,   548,   561,   574,   584,   591,
     598,   602,   609,   616,   624,   628,   632,   636,   640,   644,
     651,   655,   662,   666,   670,   674,   678,   685,   696,   701,
     706,   715,   724,   729,   737,   742,   747,   756,   765,   770,
     778,   784,   795,   801,   808,   812,   819,   825,   831,   837,
     843,   849,   855,   861,   867,   873,   879,   885,   891,   895,
     902,   911,   917,   921,   925,   934,   939,   944,   949,   956,
     960,   964,   968,   974,   980,   984,   988,   995,   999,  1006,
    1011,  1018
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  static const char *const yy_sname[] =
  {
  "end of file", "error", "invalid token", "T_INT_LITERAL", "T_ID",
  "T_STRING_LITERAL", "T_CHARACTER_LITERAL", "T_DECIMAL_LITERAL", "T_PLUS",
  "T_MINUS", "T_TIMES", "T_DIVIDE", "T_LPAREN", "T_RPAREN", "T_LBRACE",
  "T_RBRACE", "T_LBRACKET", "T_RBRACKET", "T_SEMICOLON", "T_COMMA",
  "T_ASSIGN", "T_PLUS_ASSIGN", "T_MINUS_ASSIGN", "T_INCREMENT",
  "T_DECREMENT", "T_LESS", "T_GREATER", "T_LESS_EQUAL", "T_GREATER_EQUAL",
  "T_EQUAL", "T_NOT_EQUAL", "T_NOT", "T_AND", "T_OR", "T_INT", "T_DOUBLE",
  "T_BOOLEAN", "T_CHARACTER", "T_VOID", "T_STRING", "T_IF", "T_ELSE",
  "T_ELSEIF", "T_EXIT", "T_PRINT", "T_TRUE", "T_FALSE", "T_FOR", "T_WHILE",
  "T_CONTINUE", "T_BREAK", "T_RETURN", "UMINUS", "UPLUS", "$accept",
  "program", "external_list", "external_decl", "function_decl", "type",
  "param_list_opt", "param_list", "param", "block", "statement_list",
  "statement", "declaration", "declarator_list", "declarator", "init_var",
  "init_array", "expression_list", "assignment", "return_stmt",
  "print_stmt", "exit_stmt", "if_stmt", "elseif_list", "elseif_clause",
  "else_opt", "while_stmt", "for_stmt", "for_init_opt", "for_cond_opt",
  "for_update_opt", "call_stmt", "increment_stmt", "decrement_stmt",
  "opvalue", "bracket_value", "paren_expression", "expression",
  "cast_expression", "cast_value", "unary", "primary", "argument_list_opt",
  "argument_list", "empty", YY_NULLPTR
  };
  return yy_sname[yysymbol];
}
#endif

#define YYPACT_NINF (-161)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-95)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -161,     9,   241,  -161,  -161,    -5,   147,  -161,    39,    39,
    -161,  -161,  -161,  -161,  -161,  -161,    14,    29,    42,    48,
      51,    72,    90,    30,  -161,  -161,    28,  -161,  -161,   110,
     120,   139,   148,   151,  -161,  -161,  -161,   154,   161,   180,
      71,    -2,    30,    21,  -161,  -161,  -161,  -161,    95,    95,
      30,    77,    77,    95,  -161,  -161,   100,  -161,   162,   135,
    -161,  -161,   200,  -161,   185,    30,  -161,  -161,  -161,  -161,
      30,    30,    30,   290,    30,  -161,  -161,  -161,   466,    68,
     183,  -161,  -161,  -161,  -161,  -161,  -161,  -161,  -161,  -161,
    -161,    30,    30,    30,  -161,  -161,  -161,  -161,  -161,   466,
     195,   190,  -161,  -161,  -161,   194,  -161,  -161,   386,   204,
     206,  -161,  -161,   207,   208,    30,    30,    30,    30,  -161,
      30,    30,    30,    30,    30,    30,    30,    30,  -161,   218,
    -161,   175,   396,   215,   220,   147,  -161,  -161,   213,  -161,
    -161,   167,    34,   466,  -161,   422,    96,    21,   357,  -161,
     237,   466,   466,   466,  -161,    30,  -161,  -161,  -161,  -161,
    -161,  -161,    60,    60,  -161,  -161,   166,   166,   166,   166,
     498,   498,   492,    20,     7,   228,  -161,  -161,   431,    30,
     228,   242,   239,   235,  -161,  -161,   240,   303,   466,  -161,
     236,  -161,   466,  -161,    73,   243,   466,  -161,  -161,  -161,
     228,    96,   238,   246,    64,  -161,   347,  -161,  -161,   248,
    -161,  -161,   223,   228,   251,  -161,  -161,  -161,  -161,   247,
    -161,  -161,   466,  -161,    30,  -161,  -161,  -161,  -161,  -161,
    -161,    30,   228,    63,   466,   457,  -161,  -161,    30,   228,
     466,  -161
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
     131,     0,     2,     4,     1,    90,     0,   131,     0,     0,
       8,     9,    10,    11,    12,    13,     0,     0,     0,     0,
       0,     0,     0,    53,     3,     5,     0,    37,     6,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       0,     0,   131,     0,   120,   122,   123,   121,     0,     0,
       0,     0,     0,     0,   124,   125,     0,   109,   119,     0,
     108,   118,     0,    21,    90,     0,    78,    80,    84,    86,
       0,   131,   131,   131,     0,    35,    36,   119,    52,     0,
      38,    39,    22,    23,    28,    33,    34,    26,    24,    25,
      29,     0,     0,     0,    79,    85,    27,    81,    87,   129,
       0,   127,   128,    93,    92,     0,   117,   116,     0,     0,
       0,   115,    95,     0,     0,     0,     0,     0,     0,    94,
       0,     0,     0,     0,     0,     0,     0,     0,    19,     0,
      20,   119,     0,     0,     0,     0,    64,    65,     0,    66,
      67,   119,     0,    68,    69,     0,   131,     0,     0,    42,
       0,    49,    50,    51,    77,     0,    91,   126,    82,    88,
      83,    89,   104,   105,   106,   107,   100,   101,   102,   103,
      98,    99,    97,    96,     0,     0,    55,    54,     0,   131,
       0,     0,     0,    14,    16,    15,     0,     0,    43,    44,
       0,    40,   130,   131,   126,     0,    70,    71,    62,    18,
       0,     0,   131,     0,   131,    58,   131,     7,    17,     0,
      41,    46,     0,     0,     0,    57,    56,    61,    72,     0,
      73,    74,    75,    76,     0,   112,   111,   114,   113,   110,
      60,     0,     0,     0,    47,     0,    63,    45,     0,     0,
      48,    59
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -161,  -161,  -161,  -161,  -161,    12,  -161,  -161,    65,  -160,
    -161,   205,   196,  -161,   118,  -161,  -161,  -161,     0,  -161,
    -161,  -161,  -161,  -161,  -161,  -161,  -161,  -161,  -161,  -161,
    -161,     3,   -70,   -69,     4,   123,    10,    -6,  -161,  -161,
      74,  -161,    53,  -161,     1
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     1,     2,    24,    25,   129,   182,   183,   184,    27,
      62,    28,    29,    80,    81,   149,   210,   233,    56,    31,
      32,    33,    34,   204,   215,   216,    35,    36,   138,   195,
     219,    57,    38,    39,    77,   105,    41,    99,   189,   229,
      60,    61,   100,   101,   102
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      59,     3,    30,   139,   140,    37,    40,    42,    63,     4,
      58,    43,    66,    68,    26,   193,    96,    78,    67,    69,
     198,    97,    98,   147,   103,   104,    70,   148,   115,   116,
     117,   118,    79,    44,     5,    45,    46,    47,    48,    49,
     207,    71,    50,    64,   108,   120,   121,   122,   123,   124,
     125,    65,   126,   230,    72,   109,   110,    97,    98,    59,
      73,    53,    30,    74,   132,    37,    40,   143,   145,   131,
     117,   118,   236,   137,   144,    54,    55,   141,   237,   241,
     146,    64,   238,   142,   147,   151,   152,   153,   148,    90,
      75,    91,    92,    93,    94,    95,   -94,   -94,    44,    64,
      45,    46,    47,    48,    49,   213,   214,    50,    76,   162,
     163,   164,   165,   112,   166,   167,   168,   169,   170,   171,
     172,   173,   106,   107,   133,   134,    53,   111,    82,   178,
      10,    11,    12,    13,    14,    15,   220,   221,    83,    58,
      54,    55,   188,   115,   116,   117,   118,   185,   119,   192,
      44,     5,    45,    46,    47,    48,    49,    84,   181,    50,
     120,   121,   122,   123,   124,   125,    85,   126,   127,    86,
      51,    52,    87,   196,   115,   116,   117,   118,    53,    88,
     197,   108,    91,    92,    93,   113,   114,    91,    92,    93,
      94,    95,    54,    55,   205,    91,    92,    93,    89,   203,
     222,    43,   150,   211,     5,   217,   218,   223,   154,   155,
     141,   156,     6,   181,     7,   128,   142,   158,   234,   159,
     160,   161,   174,     8,     9,   235,   225,   226,   176,   227,
     228,   179,   240,   177,    10,    11,    12,    13,    14,    15,
      16,   190,     7,    17,    18,     5,   199,    19,    20,    21,
      22,    23,   200,     6,   201,     7,   148,   202,   209,   212,
     232,   206,   224,   231,     8,     9,   208,   130,   191,   136,
     186,     0,     0,     0,     0,    10,    11,    12,    13,    14,
      15,    16,     0,     0,    17,    18,     0,     0,    19,    20,
      21,    22,    23,    44,     5,    45,    46,    47,    48,    49,
       0,     0,   135,     0,     0,     0,    44,     5,    45,    46,
      47,    48,    49,     8,     9,    50,     0,     0,     0,     0,
       0,    53,     0,     0,    10,    11,    12,    13,    14,    15,
       0,     0,     0,     0,    53,    54,    55,    10,    11,    12,
      13,    14,    15,     0,     0,     0,     0,     0,    54,    55,
      44,     5,    45,    46,    47,    48,    49,     0,     0,   135,
      44,     5,    45,    46,    47,    48,    49,     0,     0,   187,
       8,     9,     0,     0,     0,     0,     0,     0,    53,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    53,     0,
       0,     0,    54,    55,   115,   116,   117,   118,     0,   157,
       0,     0,    54,    55,   115,   116,   117,   118,     0,   175,
       0,   120,   121,   122,   123,   124,   125,     0,   126,   127,
       0,   120,   121,   122,   123,   124,   125,     0,   126,   127,
     115,   116,   117,   118,     0,   180,     0,     0,     0,   115,
     116,   117,   118,     0,   194,     0,     0,   120,   121,   122,
     123,   124,   125,     0,   126,   127,   120,   121,   122,   123,
     124,   125,     0,   126,   127,   115,   116,   117,   118,     0,
     239,     0,     0,     0,   115,   116,   117,   118,     0,     0,
       0,     0,   120,   121,   122,   123,   124,   125,     0,   126,
     127,   120,   121,   122,   123,   124,   125,     0,   126,   127,
     115,   116,   117,   118,     0,     0,   115,   116,   117,   118,
       0,     0,     0,     0,     0,     0,     0,   120,   121,   122,
     123,   124,   125,   120,   121,   122,   123
};

static const yytype_int16 yycheck[] =
{
       6,     0,     2,    73,    73,     2,     2,    12,     7,     0,
       6,    16,     8,     9,     2,   175,    18,    23,     8,     9,
     180,    23,    24,    16,     3,     4,    12,    20,     8,     9,
      10,    11,     4,     3,     4,     5,     6,     7,     8,     9,
     200,    12,    12,     4,    50,    25,    26,    27,    28,    29,
      30,    12,    32,   213,    12,    51,    52,    23,    24,    65,
      12,    31,    62,    12,    70,    62,    62,    73,    74,    65,
      10,    11,   232,    73,    73,    45,    46,    73,    15,   239,
      12,     4,    19,    73,    16,    91,    92,    93,    20,    18,
      18,    20,    21,    22,    23,    24,    23,    24,     3,     4,
       5,     6,     7,     8,     9,    41,    42,    12,    18,   115,
     116,   117,   118,    13,   120,   121,   122,   123,   124,   125,
     126,   127,    48,    49,    71,    72,    31,    53,    18,   135,
      34,    35,    36,    37,    38,    39,   206,   206,    18,   135,
      45,    46,   148,     8,     9,    10,    11,   146,    13,   155,
       3,     4,     5,     6,     7,     8,     9,    18,   146,    12,
      25,    26,    27,    28,    29,    30,    18,    32,    33,    18,
      23,    24,    18,   179,     8,     9,    10,    11,    31,    18,
     179,   187,    20,    21,    22,    23,    24,    20,    21,    22,
      23,    24,    45,    46,   193,    20,    21,    22,    18,   187,
     206,    16,    19,   202,     4,   204,   206,   206,    13,    19,
     206,    17,    12,   201,    14,    15,   206,    13,   224,    13,
      13,    13,     4,    23,    24,   231,     3,     4,    13,     6,
       7,    18,   238,    13,    34,    35,    36,    37,    38,    39,
      40,     4,    14,    43,    44,     4,     4,    47,    48,    49,
      50,    51,    13,    12,    19,    14,    20,    17,    20,    13,
      13,    18,    14,    12,    23,    24,   201,    62,   150,    73,
     147,    -1,    -1,    -1,    -1,    34,    35,    36,    37,    38,
      39,    40,    -1,    -1,    43,    44,    -1,    -1,    47,    48,
      49,    50,    51,     3,     4,     5,     6,     7,     8,     9,
      -1,    -1,    12,    -1,    -1,    -1,     3,     4,     5,     6,
       7,     8,     9,    23,    24,    12,    -1,    -1,    -1,    -1,
      -1,    31,    -1,    -1,    34,    35,    36,    37,    38,    39,
      -1,    -1,    -1,    -1,    31,    45,    46,    34,    35,    36,
      37,    38,    39,    -1,    -1,    -1,    -1,    -1,    45,    46,
       3,     4,     5,     6,     7,     8,     9,    -1,    -1,    12,
       3,     4,     5,     6,     7,     8,     9,    -1,    -1,    12,
      23,    24,    -1,    -1,    -1,    -1,    -1,    -1,    31,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    31,    -1,
      -1,    -1,    45,    46,     8,     9,    10,    11,    -1,    13,
      -1,    -1,    45,    46,     8,     9,    10,    11,    -1,    13,
      -1,    25,    26,    27,    28,    29,    30,    -1,    32,    33,
      -1,    25,    26,    27,    28,    29,    30,    -1,    32,    33,
       8,     9,    10,    11,    -1,    13,    -1,    -1,    -1,     8,
       9,    10,    11,    -1,    13,    -1,    -1,    25,    26,    27,
      28,    29,    30,    -1,    32,    33,    25,    26,    27,    28,
      29,    30,    -1,    32,    33,     8,     9,    10,    11,    -1,
      13,    -1,    -1,    -1,     8,     9,    10,    11,    -1,    -1,
      -1,    -1,    25,    26,    27,    28,    29,    30,    -1,    32,
      33,    25,    26,    27,    28,    29,    30,    -1,    32,    33,
       8,     9,    10,    11,    -1,    -1,     8,     9,    10,    11,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    25,    26,    27,
      28,    29,    30,    25,    26,    27,    28
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    55,    56,    98,     0,     4,    12,    14,    23,    24,
      34,    35,    36,    37,    38,    39,    40,    43,    44,    47,
      48,    49,    50,    51,    57,    58,    59,    63,    65,    66,
      72,    73,    74,    75,    76,    80,    81,    85,    86,    87,
      88,    90,    12,    16,     3,     5,     6,     7,     8,     9,
      12,    23,    24,    31,    45,    46,    72,    85,    88,    91,
      94,    95,    64,    98,     4,    12,    88,    90,    88,    90,
      12,    12,    12,    12,    12,    18,    18,    88,    91,     4,
      67,    68,    18,    18,    18,    18,    18,    18,    18,    18,
      18,    20,    21,    22,    23,    24,    18,    23,    24,    91,
      96,    97,    98,     3,     4,    89,    94,    94,    91,    88,
      88,    94,    13,    23,    24,     8,     9,    10,    11,    13,
      25,    26,    27,    28,    29,    30,    32,    33,    15,    59,
      65,    88,    91,    96,    96,    12,    66,    72,    82,    86,
      87,    88,    90,    91,    98,    91,    12,    16,    20,    69,
      19,    91,    91,    91,    13,    19,    17,    13,    13,    13,
      13,    13,    91,    91,    91,    91,    91,    91,    91,    91,
      91,    91,    91,    91,     4,    13,    13,    13,    91,    18,
      13,    59,    60,    61,    62,    98,    89,    12,    91,    92,
       4,    68,    91,    63,    13,    83,    91,    98,    63,     4,
      13,    19,    17,    59,    77,    98,    18,    63,    62,    20,
      70,    98,    13,    41,    42,    78,    79,    98,    72,    84,
      86,    87,    91,    98,    14,     3,     4,     6,     7,    93,
      63,    12,    13,    71,    91,    91,    63,    15,    19,    13,
      91,    63
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    54,    55,    56,    56,    57,    57,    58,    59,    59,
      59,    59,    59,    59,    60,    60,    61,    61,    62,    63,
      64,    64,    65,    65,    65,    65,    65,    65,    65,    65,
      65,    65,    65,    65,    65,    65,    65,    65,    66,    67,
      67,    67,    68,    69,    69,    70,    70,    71,    71,    72,
      72,    72,    73,    73,    74,    75,    76,    77,    77,    78,
      79,    79,    80,    81,    82,    82,    82,    82,    82,    82,
      83,    83,    84,    84,    84,    84,    84,    85,    86,    86,
      86,    86,    86,    86,    87,    87,    87,    87,    87,    87,
      88,    88,    89,    89,    90,    90,    91,    91,    91,    91,
      91,    91,    91,    91,    91,    91,    91,    91,    91,    91,
      92,    93,    93,    93,    93,    94,    94,    94,    94,    95,
      95,    95,    95,    95,    95,    95,    95,    96,    96,    97,
      97,    98
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     1,     1,     1,     6,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     3,     2,     3,
       2,     1,     2,     2,     2,     2,     2,     2,     2,     2,
       1,     1,     1,     2,     2,     2,     2,     1,     2,     1,
       3,     5,     2,     2,     2,     4,     1,     1,     3,     3,
       3,     3,     2,     1,     4,     4,     7,     2,     1,     5,
       2,     1,     5,     9,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     4,     2,     2,
       2,     2,     4,     4,     2,     2,     2,     2,     4,     4,
       1,     4,     1,     1,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     1,     1,
       4,     1,     1,     1,     1,     2,     2,     2,     1,     1,
       1,     1,     1,     1,     1,     1,     3,     1,     1,     1,
       3,     0
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
  YYLTYPE *yylloc;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif



static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yystrlen (yysymbol_name (yyarg[yyi]));
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp = yystpcpy (yyp, yysymbol_name (yyarg[yyi++]));
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      yyerror_range[1] = yylloc;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END
  *++yylsp = yylloc;

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: external_list  */
#line 198 "../parser/parser.y"
    {
        ast = new Node("Program", (yyvsp[0].node), (yylsp[0]).first_line);

        (yyval.node) = ast;
    }
#line 1872 "../parser/parser.tab.c"
    break;

  case 3: /* external_list: external_list external_decl  */
#line 206 "../parser/parser.y"
                               {
        (yyval.node) = (yyvsp[-1].node);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 1881 "../parser/parser.tab.c"
    break;

  case 4: /* external_list: empty  */
#line 211 "../parser/parser.y"
    {
        (yyval.node) = new Node("ExternalList", 0, (yylsp[-1]).first_line);
    }
#line 1889 "../parser/parser.tab.c"
    break;

  case 5: /* external_decl: function_decl  */
#line 218 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1897 "../parser/parser.tab.c"
    break;

  case 6: /* external_decl: statement  */
#line 222 "../parser/parser.y"
    {
        Error::semantic("all statements must be inside a function", (yylsp[0]).first_line);
        YYERROR;
    }
#line 1906 "../parser/parser.tab.c"
    break;

  case 7: /* function_decl: type T_ID T_LPAREN param_list_opt T_RPAREN block  */
#line 230 "../parser/parser.y"
    {
        std::string name((yyvsp[-4].sval));
        (yyval.node) = new Node("FunctionDeclaration", name, (yylsp[-5]).first_line);
        (yyval.node)->addChild((yyvsp[-5].node));
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));

        #ifdef PHASE_SEMANTIC
            bool duplicate = symbolTable.lookup(name, name, (yylsp[-5]).first_line) != nullptr;
            if(!duplicate){
                symbolTable.insertSymbol(name, (yylsp[-5]).first_line, new Symbol((yyvsp[-5].node), (yyval.node)));
                auto params = (yyval.node)->getChildren()[1]->getChildren();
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
                        const Symbol* symSize = symbolTable.lookup(name, symName, (yylsp[-5]).first_line);
                        sym->updateArraySizeSymbol(symSize);
                    }
                    symbolTable.insertSymbol(name, sym);
                }
            }
            else{
                Error::semantic("Function '" + name + "' already exists." , (yylsp[-5]).first_line);
                while(!symbols.empty()){
                    delete symbols.front();
                    symbols.pop();
                }
            }
        #endif

        free((yyvsp[-4].sval));
    }
#line 1951 "../parser/parser.tab.c"
    break;

  case 8: /* type: T_INT  */
#line 274 "../parser/parser.y"
    {
        (yyval.node) = new Node("Type", std::string("int"), (yylsp[0]).first_line);
    }
#line 1959 "../parser/parser.tab.c"
    break;

  case 9: /* type: T_DOUBLE  */
#line 278 "../parser/parser.y"
    {
        (yyval.node) = new Node("Type", std::string("double"), (yylsp[0]).first_line);
    }
#line 1967 "../parser/parser.tab.c"
    break;

  case 10: /* type: T_BOOLEAN  */
#line 282 "../parser/parser.y"
    {
        (yyval.node) = new Node("Type", std::string("boolean"), (yylsp[0]).first_line);
    }
#line 1975 "../parser/parser.tab.c"
    break;

  case 11: /* type: T_CHARACTER  */
#line 286 "../parser/parser.y"
    {
        (yyval.node) = new Node("Type", std::string("character"), (yylsp[0]).first_line);
    }
#line 1983 "../parser/parser.tab.c"
    break;

  case 12: /* type: T_VOID  */
#line 290 "../parser/parser.y"
    {
        (yyval.node) = new Node("Type", std::string("void"), (yylsp[0]).first_line);
    }
#line 1991 "../parser/parser.tab.c"
    break;

  case 13: /* type: T_STRING  */
#line 294 "../parser/parser.y"
    {
        (yyval.node) = new Node("Type", std::string("string"), (yylsp[0]).first_line);
    }
#line 1999 "../parser/parser.tab.c"
    break;

  case 14: /* param_list_opt: param_list  */
#line 301 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 2007 "../parser/parser.tab.c"
    break;

  case 15: /* param_list_opt: empty  */
#line 305 "../parser/parser.y"
    {
        (yyval.node) = new Node("ParameterList", (yylsp[-1]).first_line);
    }
#line 2015 "../parser/parser.tab.c"
    break;

  case 16: /* param_list: param  */
#line 312 "../parser/parser.y"
    {
        (yyval.node) = new Node("ParameterList", (yylsp[0]).first_line);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2024 "../parser/parser.tab.c"
    break;

  case 17: /* param_list: param_list T_COMMA param  */
#line 317 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[-2].node);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2033 "../parser/parser.tab.c"
    break;

  case 18: /* param: type T_ID  */
#line 325 "../parser/parser.y"
    {
        std::string name((yyvsp[0].sval));
        (yyval.node) = new Node("Parameter", name, (yylsp[-1]).first_line);
        free((yyvsp[0].sval));
        (yyval.node)->addChild((yyvsp[-1].node));
    }
#line 2044 "../parser/parser.tab.c"
    break;

  case 19: /* block: T_LBRACE statement_list T_RBRACE  */
#line 335 "../parser/parser.y"
    {
        (yyval.node) = new Node("Block", (yyvsp[-1].node), (yylsp[-2]).first_line);
    }
#line 2052 "../parser/parser.tab.c"
    break;

  case 20: /* statement_list: statement_list statement  */
#line 342 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2061 "../parser/parser.tab.c"
    break;

  case 21: /* statement_list: empty  */
#line 347 "../parser/parser.y"
    {
        (yyval.node) = new Node("StatementList", (yylsp[-1]).first_line);
    }
#line 2069 "../parser/parser.tab.c"
    break;

  case 22: /* statement: declaration T_SEMICOLON  */
#line 354 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 2077 "../parser/parser.tab.c"
    break;

  case 23: /* statement: assignment T_SEMICOLON  */
#line 358 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 2085 "../parser/parser.tab.c"
    break;

  case 24: /* statement: increment_stmt T_SEMICOLON  */
#line 362 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 2093 "../parser/parser.tab.c"
    break;

  case 25: /* statement: decrement_stmt T_SEMICOLON  */
#line 366 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 2101 "../parser/parser.tab.c"
    break;

  case 26: /* statement: call_stmt T_SEMICOLON  */
#line 370 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 2109 "../parser/parser.tab.c"
    break;

  case 27: /* statement: paren_expression T_SEMICOLON  */
#line 374 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 2117 "../parser/parser.tab.c"
    break;

  case 28: /* statement: return_stmt T_SEMICOLON  */
#line 378 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 2125 "../parser/parser.tab.c"
    break;

  case 29: /* statement: opvalue T_SEMICOLON  */
#line 382 "../parser/parser.y"
    {
        Error::parser("Standalone variable or array access.", (yylsp[-1]).first_line);
        YYERROR;
    }
#line 2134 "../parser/parser.tab.c"
    break;

  case 30: /* statement: if_stmt  */
#line 387 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 2142 "../parser/parser.tab.c"
    break;

  case 31: /* statement: while_stmt  */
#line 391 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 2150 "../parser/parser.tab.c"
    break;

  case 32: /* statement: for_stmt  */
#line 395 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 2158 "../parser/parser.tab.c"
    break;

  case 33: /* statement: print_stmt T_SEMICOLON  */
#line 399 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 2166 "../parser/parser.tab.c"
    break;

  case 34: /* statement: exit_stmt T_SEMICOLON  */
#line 403 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 2174 "../parser/parser.tab.c"
    break;

  case 35: /* statement: T_CONTINUE T_SEMICOLON  */
#line 407 "../parser/parser.y"
    {
        (yyval.node) = new Node("ContinueStatement", (yylsp[-1]).first_line);
    }
#line 2182 "../parser/parser.tab.c"
    break;

  case 36: /* statement: T_BREAK T_SEMICOLON  */
#line 411 "../parser/parser.y"
    {
        (yyval.node) = new Node("BreakStatement", (yylsp[-1]).first_line);
    }
#line 2190 "../parser/parser.tab.c"
    break;

  case 37: /* statement: block  */
#line 415 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 2198 "../parser/parser.tab.c"
    break;

  case 38: /* declaration: type declarator_list  */
#line 422 "../parser/parser.y"
    {
        (yyval.node) = new Node("Declaration", (yylsp[-1]).first_line);
        (yyval.node)->addChild((yyvsp[-1].node));
        (yyval.node)->addChild((yyvsp[0].node));

        #ifdef PHASE_SEMANTIC
            if ((yyvsp[0].node)->getKind() == "DeclaratorList") {
                auto children = (yyvsp[0].node)->getChildren();
                for (std::size_t i = 0; i<children.size(); i++) {
                    symbols.push(new Symbol((yyvsp[-1].node), children[i]));
                }
            }
            else if((yyvsp[0].node)->getKind() == "ArrayDeclarator"){
                symbols.push(new Symbol((yyvsp[-1].node), (yyvsp[0].node)));
            }
        #endif
    }
#line 2220 "../parser/parser.tab.c"
    break;

  case 39: /* declarator_list: declarator  */
#line 443 "../parser/parser.y"
    {
        (yyval.node) = new Node("DeclaratorList", (yylsp[0]).first_line);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2229 "../parser/parser.tab.c"
    break;

  case 40: /* declarator_list: declarator_list T_COMMA declarator  */
#line 448 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[-2].node);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2238 "../parser/parser.tab.c"
    break;

  case 41: /* declarator_list: T_ID T_LBRACKET bracket_value T_RBRACKET init_array  */
#line 453 "../parser/parser.y"
    {
        std::string name((yyvsp[-4].sval));
        (yyval.node) = new Node("ArrayDeclarator", name, (yylsp[-4]).first_line);
        free((yyvsp[-4].sval));
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2250 "../parser/parser.tab.c"
    break;

  case 42: /* declarator: T_ID init_var  */
#line 464 "../parser/parser.y"
    {
        std::string name((yyvsp[-1].sval));
        (yyval.node) = new Node("Declarator", name, (yylsp[-1]).first_line);
        free((yyvsp[-1].sval));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2261 "../parser/parser.tab.c"
    break;

  case 43: /* init_var: T_ASSIGN expression  */
#line 474 "../parser/parser.y"
    {
        (yyval.node) = new Node("Initializer", (yyvsp[0].node), (yylsp[-1]).first_line);
    }
#line 2269 "../parser/parser.tab.c"
    break;

  case 44: /* init_var: T_ASSIGN cast_expression  */
#line 478 "../parser/parser.y"
    {
        (yyval.node) = new Node("Initializer", (yyvsp[0].node), (yylsp[-1]).first_line);
    }
#line 2277 "../parser/parser.tab.c"
    break;

  case 45: /* init_array: T_ASSIGN T_LBRACE expression_list T_RBRACE  */
#line 486 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 2285 "../parser/parser.tab.c"
    break;

  case 46: /* init_array: empty  */
#line 490 "../parser/parser.y"
    {
        (yyval.node) = nullptr;
    }
#line 2293 "../parser/parser.tab.c"
    break;

  case 47: /* expression_list: expression  */
#line 497 "../parser/parser.y"
    {
        (yyval.node) = new Node("InitializationList", (yylsp[0]).first_line);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2302 "../parser/parser.tab.c"
    break;

  case 48: /* expression_list: expression_list T_COMMA expression  */
#line 502 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[-2].node);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2311 "../parser/parser.tab.c"
    break;

  case 49: /* assignment: opvalue T_ASSIGN expression  */
#line 510 "../parser/parser.y"
    {
        (yyval.node) = new Node("Assignment", (yyvsp[-2].node),(yyvsp[0].node), (yylsp[-2]).first_line);
    }
#line 2319 "../parser/parser.tab.c"
    break;

  case 50: /* assignment: opvalue T_PLUS_ASSIGN expression  */
#line 514 "../parser/parser.y"
    {
        std::string value("+=");
        (yyval.node) = new Node("CompoundAssignment", value, (yylsp[-2]).first_line);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2330 "../parser/parser.tab.c"
    break;

  case 51: /* assignment: opvalue T_MINUS_ASSIGN expression  */
#line 521 "../parser/parser.y"
    {
        std::string value("-=");
        (yyval.node) = new Node("CompoundAssignment", value, (yylsp[-2]).first_line);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2341 "../parser/parser.tab.c"
    break;

  case 52: /* return_stmt: T_RETURN expression  */
#line 531 "../parser/parser.y"
    {
        (yyval.node) = new Node("ReturnStatement", (yyvsp[0].node), (yylsp[-1]).first_line);
    }
#line 2349 "../parser/parser.tab.c"
    break;

  case 53: /* return_stmt: T_RETURN  */
#line 535 "../parser/parser.y"
    {
        (yyval.node) = new Node("ReturnStatement", (yylsp[0]).first_line);
    }
#line 2357 "../parser/parser.tab.c"
    break;

  case 54: /* print_stmt: T_PRINT T_LPAREN argument_list_opt T_RPAREN  */
#line 542 "../parser/parser.y"
    {
        (yyval.node) = new Node("PrintStatement", (yyvsp[-1].node), (yylsp[-3]).first_line);
    }
#line 2365 "../parser/parser.tab.c"
    break;

  case 55: /* exit_stmt: T_EXIT T_LPAREN argument_list_opt T_RPAREN  */
#line 549 "../parser/parser.y"
    {
        if((yyvsp[-1].node)->getChildren().size() >1){
            Error::parser("Can not have more than 1 argument", (yylsp[-3]).first_line);
            YYERROR;
        }
        else{
            (yyval.node) = new Node("ExitStatement", (yyvsp[-1].node), (yylsp[-3]).first_line);
        }
    }
#line 2379 "../parser/parser.tab.c"
    break;

  case 56: /* if_stmt: T_IF T_LPAREN expression T_RPAREN block elseif_list else_opt  */
#line 562 "../parser/parser.y"
    {
        (yyval.node) = new Node("IfStatement", (yyvsp[-4].node), (yyvsp[-2].node), (yylsp[-6]).first_line);
        if((yyvsp[-1].node)){
            (yyval.node)->addChild((yyvsp[-1].node));
        }
        if((yyvsp[0].node)){
            (yyval.node)->addChild((yyvsp[0].node));
        }
    }
#line 2393 "../parser/parser.tab.c"
    break;

  case 57: /* elseif_list: elseif_list elseif_clause  */
#line 575 "../parser/parser.y"
    {
        if((yyvsp[-1].node) == nullptr){
            (yyval.node) = new Node("ElseIfList", (yylsp[-1]).first_line);
        }
        else{
            (yyval.node) = (yyvsp[-1].node);
        }
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2407 "../parser/parser.tab.c"
    break;

  case 58: /* elseif_list: empty  */
#line 585 "../parser/parser.y"
    {
        (yyval.node) = nullptr;
    }
#line 2415 "../parser/parser.tab.c"
    break;

  case 59: /* elseif_clause: T_ELSEIF T_LPAREN expression T_RPAREN block  */
#line 592 "../parser/parser.y"
    {
        (yyval.node) = new Node("ElseIfClause", (yyvsp[-2].node), (yyvsp[0].node), (yylsp[-4]).first_line);
    }
#line 2423 "../parser/parser.tab.c"
    break;

  case 60: /* else_opt: T_ELSE block  */
#line 599 "../parser/parser.y"
    {
        (yyval.node) = new Node("ElseClause", (yyvsp[0].node), (yylsp[-1]).first_line);
    }
#line 2431 "../parser/parser.tab.c"
    break;

  case 61: /* else_opt: empty  */
#line 603 "../parser/parser.y"
    {
        (yyval.node) = nullptr;
    }
#line 2439 "../parser/parser.tab.c"
    break;

  case 62: /* while_stmt: T_WHILE T_LPAREN expression T_RPAREN block  */
#line 610 "../parser/parser.y"
    {
        (yyval.node) = new Node("WhileStatement", (yyvsp[-2].node), (yyvsp[0].node), (yylsp[-4]).first_line);
    }
#line 2447 "../parser/parser.tab.c"
    break;

  case 63: /* for_stmt: T_FOR T_LPAREN for_init_opt T_SEMICOLON for_cond_opt T_SEMICOLON for_update_opt T_RPAREN block  */
#line 617 "../parser/parser.y"
    {
        (yyval.node) = new Node("ForStatement",(yyvsp[-6].node), (yyvsp[-4].node), (yyvsp[-2].node), (yylsp[-8]).first_line);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2456 "../parser/parser.tab.c"
    break;

  case 64: /* for_init_opt: declaration  */
#line 625 "../parser/parser.y"
    {
        (yyval.node) = new Node("ForInit", (yyvsp[0].node), (yylsp[0]).first_line);
    }
#line 2464 "../parser/parser.tab.c"
    break;

  case 65: /* for_init_opt: assignment  */
#line 629 "../parser/parser.y"
    {
        (yyval.node) = new Node("ForInit", (yyvsp[0].node), (yylsp[0]).first_line);
    }
#line 2472 "../parser/parser.tab.c"
    break;

  case 66: /* for_init_opt: increment_stmt  */
#line 633 "../parser/parser.y"
    {
        (yyval.node) = new Node("ForInit", (yyvsp[0].node), (yylsp[0]).first_line);
    }
#line 2480 "../parser/parser.tab.c"
    break;

  case 67: /* for_init_opt: decrement_stmt  */
#line 637 "../parser/parser.y"
    {
        (yyval.node) = new Node("ForInit", (yyvsp[0].node), (yylsp[0]).first_line);
    }
#line 2488 "../parser/parser.tab.c"
    break;

  case 68: /* for_init_opt: expression  */
#line 641 "../parser/parser.y"
    {
        (yyval.node) = new Node("ForInit", (yyvsp[0].node), (yylsp[0]).first_line);
    }
#line 2496 "../parser/parser.tab.c"
    break;

  case 69: /* for_init_opt: empty  */
#line 645 "../parser/parser.y"
    {
        (yyval.node) = new Node("ForInit", (yylsp[-1]).first_line);
    }
#line 2504 "../parser/parser.tab.c"
    break;

  case 70: /* for_cond_opt: expression  */
#line 652 "../parser/parser.y"
    {
        (yyval.node) = new Node("ForCondition", (yyvsp[0].node), (yylsp[0]).first_line);
    }
#line 2512 "../parser/parser.tab.c"
    break;

  case 71: /* for_cond_opt: empty  */
#line 656 "../parser/parser.y"
    {
        (yyval.node) = new Node("ForCondition", (yylsp[-1]).first_line);
    }
#line 2520 "../parser/parser.tab.c"
    break;

  case 72: /* for_update_opt: assignment  */
#line 663 "../parser/parser.y"
    {
        (yyval.node) = new Node("ForUpdate", (yyvsp[0].node), (yylsp[0]).first_line);
    }
#line 2528 "../parser/parser.tab.c"
    break;

  case 73: /* for_update_opt: increment_stmt  */
#line 667 "../parser/parser.y"
    {
        (yyval.node) = new Node("ForUpdate", (yyvsp[0].node), (yylsp[0]).first_line);
    }
#line 2536 "../parser/parser.tab.c"
    break;

  case 74: /* for_update_opt: decrement_stmt  */
#line 671 "../parser/parser.y"
    {
        (yyval.node) = new Node("ForUpdate", (yyvsp[0].node), (yylsp[0]).first_line);
    }
#line 2544 "../parser/parser.tab.c"
    break;

  case 75: /* for_update_opt: expression  */
#line 675 "../parser/parser.y"
    {
        (yyval.node) = new Node("ForUpdate", (yyvsp[0].node), (yylsp[0]).first_line);
    }
#line 2552 "../parser/parser.tab.c"
    break;

  case 76: /* for_update_opt: empty  */
#line 679 "../parser/parser.y"
    {
        (yyval.node) = new Node("ForUpdate", (yylsp[-1]).first_line);
    }
#line 2560 "../parser/parser.tab.c"
    break;

  case 77: /* call_stmt: T_ID T_LPAREN argument_list_opt T_RPAREN  */
#line 686 "../parser/parser.y"
    {
        (yyval.node) = new Node("CallStatement", (yylsp[-3]).first_line);
        std::string name((yyvsp[-3].sval));
        (yyval.node)->addChild(new Node("Identifier", name, (yylsp[-3]).first_line));
        free((yyvsp[-3].sval));
        (yyval.node)->addChild((yyvsp[-1].node)); 
    }
#line 2572 "../parser/parser.tab.c"
    break;

  case 78: /* increment_stmt: T_INCREMENT opvalue  */
#line 697 "../parser/parser.y"
    {
        (yyval.node) = new Node("PreIncrement", std::string("++"), (yylsp[-1]).first_line);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2581 "../parser/parser.tab.c"
    break;

  case 79: /* increment_stmt: opvalue T_INCREMENT  */
#line 702 "../parser/parser.y"
    {
        (yyval.node) = new Node("PostIncrement", std::string("++"), (yylsp[-1]).first_line);
        (yyval.node)->addChild((yyvsp[-1].node));
    }
#line 2590 "../parser/parser.tab.c"
    break;

  case 80: /* increment_stmt: T_INCREMENT paren_expression  */
#line 707 "../parser/parser.y"
    {
        if(!isIncrementDecrementTarget((yyvsp[0].node))){
            Error::parser("Invalid Increment target", (yylsp[-1]).first_line);
            YYERROR;
        }
        (yyval.node) = new Node("PreIncrement", std::string("++"), (yylsp[-1]).first_line);
        (yyval.node)->addChild((yyvsp[0].node)); 
    }
#line 2603 "../parser/parser.tab.c"
    break;

  case 81: /* increment_stmt: paren_expression T_INCREMENT  */
#line 716 "../parser/parser.y"
    {
        if(!isIncrementDecrementTarget((yyvsp[-1].node))){
            Error::parser("Invalid Increment target", (yylsp[-1]).first_line);
            YYERROR;
        }
        (yyval.node) = new Node("PostIncrement", std::string("++"), (yylsp[-1]).first_line);
        (yyval.node)->addChild((yyvsp[-1].node)); 
    }
#line 2616 "../parser/parser.tab.c"
    break;

  case 82: /* increment_stmt: T_LPAREN T_INCREMENT opvalue T_RPAREN  */
#line 725 "../parser/parser.y"
    {
        (yyval.node) = new Node("PreIncrement", std::string("++"), (yylsp[-3]).first_line);
        (yyval.node)->addChild((yyvsp[-1].node));
    }
#line 2625 "../parser/parser.tab.c"
    break;

  case 83: /* increment_stmt: T_LPAREN opvalue T_INCREMENT T_RPAREN  */
#line 730 "../parser/parser.y"
    {
        (yyval.node) = new Node("PostIncrement", std::string("++"), (yylsp[-3]).first_line);
        (yyval.node)->addChild((yyvsp[-2].node));
    }
#line 2634 "../parser/parser.tab.c"
    break;

  case 84: /* decrement_stmt: T_DECREMENT opvalue  */
#line 738 "../parser/parser.y"
    {
        (yyval.node) = new Node("PreDecrement", std::string("--"), (yylsp[-1]).first_line);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2643 "../parser/parser.tab.c"
    break;

  case 85: /* decrement_stmt: opvalue T_DECREMENT  */
#line 743 "../parser/parser.y"
    {
        (yyval.node) = new Node("PostDecrement", std::string("--"), (yylsp[-1]).first_line);
        (yyval.node)->addChild((yyvsp[-1].node));
    }
#line 2652 "../parser/parser.tab.c"
    break;

  case 86: /* decrement_stmt: T_DECREMENT paren_expression  */
#line 748 "../parser/parser.y"
    {
        if(!isIncrementDecrementTarget((yyvsp[0].node))){
            Error::parser("Invalid Decrement target", (yylsp[-1]).first_line);
            YYERROR;
        }
        (yyval.node) = new Node("PreDecrement", std::string("--"), (yylsp[-1]).first_line);
        (yyval.node)->addChild((yyvsp[0].node)); 
    }
#line 2665 "../parser/parser.tab.c"
    break;

  case 87: /* decrement_stmt: paren_expression T_DECREMENT  */
#line 757 "../parser/parser.y"
    {
        if(!isIncrementDecrementTarget((yyvsp[-1].node))){
            Error::parser("Invalid Decrement target", (yylsp[-1]).first_line);
            YYERROR;
        }
        (yyval.node) = new Node("PostDecrement", std::string("--"), (yylsp[-1]).first_line);
        (yyval.node)->addChild((yyvsp[-1].node)); 
    }
#line 2678 "../parser/parser.tab.c"
    break;

  case 88: /* decrement_stmt: T_LPAREN T_DECREMENT opvalue T_RPAREN  */
#line 766 "../parser/parser.y"
    {
        (yyval.node) = new Node("PreDecrement", std::string("--"), (yylsp[-3]).first_line);
        (yyval.node)->addChild((yyvsp[-1].node));
    }
#line 2687 "../parser/parser.tab.c"
    break;

  case 89: /* decrement_stmt: T_LPAREN opvalue T_DECREMENT T_RPAREN  */
#line 771 "../parser/parser.y"
    {
        (yyval.node) = new Node("PostDecrement", std::string("--"), (yylsp[-3]).first_line);
        (yyval.node)->addChild((yyvsp[-2].node));
    }
#line 2696 "../parser/parser.tab.c"
    break;

  case 90: /* opvalue: T_ID  */
#line 779 "../parser/parser.y"
    {
        std::string name((yyvsp[0].sval));
        (yyval.node) = new Node("Identifier", name, (yylsp[0]).first_line);
        free((yyvsp[0].sval));
    }
#line 2706 "../parser/parser.tab.c"
    break;

  case 91: /* opvalue: T_ID T_LBRACKET bracket_value T_RBRACKET  */
#line 785 "../parser/parser.y"
    {
        (yyval.node) = new Node("ArrayAccess", (yylsp[-3]).first_line);
        std::string name((yyvsp[-3].sval));
        (yyval.node)->addChild(new Node("Identifier", name, (yylsp[-3]).first_line));
        (yyval.node)->addChild((yyvsp[-1].node));
        free((yyvsp[-3].sval));
    }
#line 2718 "../parser/parser.tab.c"
    break;

  case 92: /* bracket_value: T_ID  */
#line 796 "../parser/parser.y"
    {
        std::string name((yyvsp[0].sval));
        (yyval.node) = new Node("Identifier", name, (yylsp[0]).first_line);
        free((yyvsp[0].sval));
    }
#line 2728 "../parser/parser.tab.c"
    break;

  case 93: /* bracket_value: T_INT_LITERAL  */
#line 802 "../parser/parser.y"
    {
        (yyval.node) = new Node("IntLiteral", (yyvsp[0].ival), (yylsp[0]).first_line);
    }
#line 2736 "../parser/parser.tab.c"
    break;

  case 94: /* paren_expression: T_LPAREN expression T_RPAREN  */
#line 809 "../parser/parser.y"
    {
        (yyval.node) = new Node("ParenthesizedExpression", (yyvsp[-1].node), (yylsp[-2]).first_line);
    }
#line 2744 "../parser/parser.tab.c"
    break;

  case 95: /* paren_expression: T_LPAREN assignment T_RPAREN  */
#line 813 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 2752 "../parser/parser.tab.c"
    break;

  case 96: /* expression: expression T_OR expression  */
#line 820 "../parser/parser.y"
    {
        (yyval.node) = new Node("BinaryOp", std::string("||"),(yylsp[-2]).first_line);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2762 "../parser/parser.tab.c"
    break;

  case 97: /* expression: expression T_AND expression  */
#line 826 "../parser/parser.y"
    {
        (yyval.node) = new Node("BinaryOp", std::string("&&"),(yylsp[-2]).first_line);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2772 "../parser/parser.tab.c"
    break;

  case 98: /* expression: expression T_EQUAL expression  */
#line 832 "../parser/parser.y"
    {
        (yyval.node) = new Node("BinaryOp", std::string("=="),(yylsp[-2]).first_line);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2782 "../parser/parser.tab.c"
    break;

  case 99: /* expression: expression T_NOT_EQUAL expression  */
#line 838 "../parser/parser.y"
    {
        (yyval.node) = new Node("BinaryOp", std::string("!="),(yylsp[-2]).first_line);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2792 "../parser/parser.tab.c"
    break;

  case 100: /* expression: expression T_LESS expression  */
#line 844 "../parser/parser.y"
    {
        (yyval.node) = new Node("BinaryOp", std::string("<"),(yylsp[-2]).first_line);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2802 "../parser/parser.tab.c"
    break;

  case 101: /* expression: expression T_GREATER expression  */
#line 850 "../parser/parser.y"
    {
        (yyval.node) = new Node("BinaryOp", std::string(">"),(yylsp[-2]).first_line);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2812 "../parser/parser.tab.c"
    break;

  case 102: /* expression: expression T_LESS_EQUAL expression  */
#line 856 "../parser/parser.y"
    {
        (yyval.node) = new Node("BinaryOp", std::string("<="),(yylsp[-2]).first_line);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2822 "../parser/parser.tab.c"
    break;

  case 103: /* expression: expression T_GREATER_EQUAL expression  */
#line 862 "../parser/parser.y"
    {
        (yyval.node) = new Node("BinaryOp", std::string(">="),(yylsp[-2]).first_line);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2832 "../parser/parser.tab.c"
    break;

  case 104: /* expression: expression T_PLUS expression  */
#line 868 "../parser/parser.y"
    {
        (yyval.node) = new Node("BinaryOp", std::string("+"),(yylsp[-2]).first_line);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2842 "../parser/parser.tab.c"
    break;

  case 105: /* expression: expression T_MINUS expression  */
#line 874 "../parser/parser.y"
    {
        (yyval.node) = new Node("BinaryOp", std::string("-"),(yylsp[-2]).first_line);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2852 "../parser/parser.tab.c"
    break;

  case 106: /* expression: expression T_TIMES expression  */
#line 880 "../parser/parser.y"
    {
        (yyval.node) = new Node("BinaryOp", std::string("*"),(yylsp[-2]).first_line);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2862 "../parser/parser.tab.c"
    break;

  case 107: /* expression: expression T_DIVIDE expression  */
#line 886 "../parser/parser.y"
    {
        (yyval.node) = new Node("BinaryOp", std::string("/"), (yylsp[-2]).first_line);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2872 "../parser/parser.tab.c"
    break;

  case 108: /* expression: unary  */
#line 892 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 2880 "../parser/parser.tab.c"
    break;

  case 109: /* expression: call_stmt  */
#line 896 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 2888 "../parser/parser.tab.c"
    break;

  case 110: /* cast_expression: T_LPAREN type T_RPAREN cast_value  */
#line 903 "../parser/parser.y"
    {
        (yyval.node) = new Node("CastExpression", (yylsp[-3]).first_line);
        (yyval.node)->addChild((yyvsp[-2].node));
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2898 "../parser/parser.tab.c"
    break;

  case 111: /* cast_value: T_ID  */
#line 912 "../parser/parser.y"
    {
        std::string id((yyvsp[0].sval));
        (yyval.node) = new Node("Identifier", id, (yylsp[0]).first_line);
        free((yyvsp[0].sval));
    }
#line 2908 "../parser/parser.tab.c"
    break;

  case 112: /* cast_value: T_INT_LITERAL  */
#line 918 "../parser/parser.y"
    {
        (yyval.node) = new Node("IntLiteral", (yyvsp[0].ival), (yylsp[0]).first_line);
    }
#line 2916 "../parser/parser.tab.c"
    break;

  case 113: /* cast_value: T_DECIMAL_LITERAL  */
#line 922 "../parser/parser.y"
    {
        (yyval.node) = new Node("DecimalLiteral", (yyvsp[0].fval), (yylsp[0]).first_line);
    }
#line 2924 "../parser/parser.tab.c"
    break;

  case 114: /* cast_value: T_CHARACTER_LITERAL  */
#line 926 "../parser/parser.y"
    {
        char value = decodeCharacterLiteral((yyvsp[0].sval));
        (yyval.node) = new Node("CharacterLiteral", value, (yylsp[0]).first_line);
        free((yyvsp[0].sval));
    }
#line 2934 "../parser/parser.tab.c"
    break;

  case 115: /* unary: T_NOT unary  */
#line 935 "../parser/parser.y"
    {
        (yyval.node) = new Node("UnaryOp", std::string("!"), (yylsp[-1]).first_line);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2943 "../parser/parser.tab.c"
    break;

  case 116: /* unary: T_MINUS unary  */
#line 940 "../parser/parser.y"
    {
        (yyval.node) = new Node("UnaryOp", std::string("-"), (yylsp[-1]).first_line);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2952 "../parser/parser.tab.c"
    break;

  case 117: /* unary: T_PLUS unary  */
#line 945 "../parser/parser.y"
    {
        (yyval.node) = new Node("UnaryOp", std::string("+"), (yylsp[-1]).first_line);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 2961 "../parser/parser.tab.c"
    break;

  case 118: /* unary: primary  */
#line 950 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 2969 "../parser/parser.tab.c"
    break;

  case 119: /* primary: opvalue  */
#line 957 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 2977 "../parser/parser.tab.c"
    break;

  case 120: /* primary: T_INT_LITERAL  */
#line 961 "../parser/parser.y"
    {
        (yyval.node) = new Node("IntLiteral", (yyvsp[0].ival), (yylsp[0]).first_line);
    }
#line 2985 "../parser/parser.tab.c"
    break;

  case 121: /* primary: T_DECIMAL_LITERAL  */
#line 965 "../parser/parser.y"
    {
        (yyval.node) = new Node("DecimalLiteral", (yyvsp[0].fval), (yylsp[0]).first_line);
    }
#line 2993 "../parser/parser.tab.c"
    break;

  case 122: /* primary: T_STRING_LITERAL  */
#line 969 "../parser/parser.y"
    {
        std::string value = decodeQuotedLiteral((yyvsp[0].sval));
        (yyval.node) = new Node("StringLiteral", value, (yylsp[0]).first_line);
        free((yyvsp[0].sval));
    }
#line 3003 "../parser/parser.tab.c"
    break;

  case 123: /* primary: T_CHARACTER_LITERAL  */
#line 975 "../parser/parser.y"
    {
        char value = decodeCharacterLiteral((yyvsp[0].sval));
        (yyval.node) = new Node("CharacterLiteral", value, (yylsp[0]).first_line);
        free((yyvsp[0].sval));
    }
#line 3013 "../parser/parser.tab.c"
    break;

  case 124: /* primary: T_TRUE  */
#line 981 "../parser/parser.y"
    {
        (yyval.node) = new Node("BooleanLiteral", true, (yylsp[0]).first_line);
    }
#line 3021 "../parser/parser.tab.c"
    break;

  case 125: /* primary: T_FALSE  */
#line 985 "../parser/parser.y"
    {
        (yyval.node) = new Node("BooleanLiteral", false, (yylsp[0]).first_line);
    }
#line 3029 "../parser/parser.tab.c"
    break;

  case 126: /* primary: T_LPAREN expression T_RPAREN  */
#line 989 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 3037 "../parser/parser.tab.c"
    break;

  case 127: /* argument_list_opt: argument_list  */
#line 996 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 3045 "../parser/parser.tab.c"
    break;

  case 128: /* argument_list_opt: empty  */
#line 1000 "../parser/parser.y"
    {
        (yyval.node) = new Node("ArgumentList", (yylsp[0]).first_line);
    }
#line 3053 "../parser/parser.tab.c"
    break;

  case 129: /* argument_list: expression  */
#line 1007 "../parser/parser.y"
    {
        (yyval.node) = new Node("ArgumentList", (yylsp[0]).first_line);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 3062 "../parser/parser.tab.c"
    break;

  case 130: /* argument_list: argument_list T_COMMA expression  */
#line 1012 "../parser/parser.y"
    {
        (yyval.node) = (yyvsp[-2].node);
        (yyval.node)->addChild((yyvsp[0].node));
    }
#line 3071 "../parser/parser.tab.c"
    break;


#line 3075 "../parser/parser.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken, &yylloc};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  yyerror_range[1] = yylloc;
  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval, &yylloc);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 1021 "../parser/parser.y"


int yyerror(const char *s) {
    Error::parser(s, yylloc.first_line);
    return 1;
}
