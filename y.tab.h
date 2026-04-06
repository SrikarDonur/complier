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

#ifndef YY_YY_Y_TAB_H_INCLUDED
# define YY_YY_Y_TAB_H_INCLUDED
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
    IDENTIFIER = 258,              /* IDENTIFIER  */
    NUMBER = 259,                  /* NUMBER  */
    CHARLIT = 260,                 /* CHARLIT  */
    STRING = 261,                  /* STRING  */
    IS = 262,                      /* IS  */
    SHOW = 263,                    /* SHOW  */
    LOOP = 264,                    /* LOOP  */
    REPEAT = 265,                  /* REPEAT  */
    ITERATE = 266,                 /* ITERATE  */
    WHEN = 267,                    /* WHEN  */
    OTHERWISE = 268,               /* OTHERWISE  */
    UNLESS = 269,                  /* UNLESS  */
    UNTIL = 270,                   /* UNTIL  */
    INPUT = 271,                   /* INPUT  */
    ASK = 272,                     /* ASK  */
    BEGIN_TOK = 273,               /* BEGIN_TOK  */
    END_TOK = 274,                 /* END_TOK  */
    FUNC = 275,                    /* FUNC  */
    RET = 276,                     /* RET  */
    CALL = 277,                    /* CALL  */
    CONST_TOK = 278,               /* CONST_TOK  */
    INT_TYPE = 279,                /* INT_TYPE  */
    FLOAT_TYPE = 280,              /* FLOAT_TYPE  */
    CHAR_TYPE = 281,               /* CHAR_TYPE  */
    DOUBLE_TYPE = 282,             /* DOUBLE_TYPE  */
    LONG_TYPE = 283,               /* LONG_TYPE  */
    SHORT_TYPE = 284,              /* SHORT_TYPE  */
    VOID_TYPE = 285,               /* VOID_TYPE  */
    BOOL_TYPE = 286,               /* BOOL_TYPE  */
    PLUS = 287,                    /* PLUS  */
    MINUS = 288,                   /* MINUS  */
    MULT = 289,                    /* MULT  */
    DIV = 290,                     /* DIV  */
    MOD = 291,                     /* MOD  */
    PLUS_ASN = 292,                /* PLUS_ASN  */
    MINUS_ASN = 293,               /* MINUS_ASN  */
    MULT_ASN = 294,                /* MULT_ASN  */
    DIV_ASN = 295,                 /* DIV_ASN  */
    MOD_ASN = 296,                 /* MOD_ASN  */
    BAND_ASN = 297,                /* BAND_ASN  */
    BOR_ASN = 298,                 /* BOR_ASN  */
    INC = 299,                     /* INC  */
    DEC = 300,                     /* DEC  */
    BAND = 301,                    /* BAND  */
    BOR = 302,                     /* BOR  */
    BXOR = 303,                    /* BXOR  */
    BNOT = 304,                    /* BNOT  */
    LSHIFT = 305,                  /* LSHIFT  */
    RSHIFT = 306,                  /* RSHIFT  */
    AND = 307,                     /* AND  */
    OR = 308,                      /* OR  */
    NOT = 309,                     /* NOT  */
    LT = 310,                      /* LT  */
    GT = 311,                      /* GT  */
    LE = 312,                      /* LE  */
    GE = 313,                      /* GE  */
    EQ = 314,                      /* EQ  */
    NE = 315,                      /* NE  */
    LPAREN = 316,                  /* LPAREN  */
    RPAREN = 317,                  /* RPAREN  */
    LBRACKET = 318,                /* LBRACKET  */
    RBRACKET = 319,                /* RBRACKET  */
    LBRACE = 320,                  /* LBRACE  */
    RBRACE = 321,                  /* RBRACE  */
    COMMA = 322,                   /* COMMA  */
    DOLLAR = 323,                  /* DOLLAR  */
    COLON = 324,                   /* COLON  */
    SWITCH = 325,                  /* SWITCH  */
    CASE_TOK = 326,                /* CASE_TOK  */
    DEFAULT_TOK = 327,             /* DEFAULT_TOK  */
    BREAK_TOK = 328,               /* BREAK_TOK  */
    CONTINUE_TOK = 329,            /* CONTINUE_TOK  */
    SIZEOF = 330,                  /* SIZEOF  */
    UMINUS = 331,                  /* UMINUS  */
    LOWER_THAN_OTHERWISE = 332     /* LOWER_THAN_OTHERWISE  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define IDENTIFIER 258
#define NUMBER 259
#define CHARLIT 260
#define STRING 261
#define IS 262
#define SHOW 263
#define LOOP 264
#define REPEAT 265
#define ITERATE 266
#define WHEN 267
#define OTHERWISE 268
#define UNLESS 269
#define UNTIL 270
#define INPUT 271
#define ASK 272
#define BEGIN_TOK 273
#define END_TOK 274
#define FUNC 275
#define RET 276
#define CALL 277
#define CONST_TOK 278
#define INT_TYPE 279
#define FLOAT_TYPE 280
#define CHAR_TYPE 281
#define DOUBLE_TYPE 282
#define LONG_TYPE 283
#define SHORT_TYPE 284
#define VOID_TYPE 285
#define BOOL_TYPE 286
#define PLUS 287
#define MINUS 288
#define MULT 289
#define DIV 290
#define MOD 291
#define PLUS_ASN 292
#define MINUS_ASN 293
#define MULT_ASN 294
#define DIV_ASN 295
#define MOD_ASN 296
#define BAND_ASN 297
#define BOR_ASN 298
#define INC 299
#define DEC 300
#define BAND 301
#define BOR 302
#define BXOR 303
#define BNOT 304
#define LSHIFT 305
#define RSHIFT 306
#define AND 307
#define OR 308
#define NOT 309
#define LT 310
#define GT 311
#define LE 312
#define GE 313
#define EQ 314
#define NE 315
#define LPAREN 316
#define RPAREN 317
#define LBRACKET 318
#define RBRACKET 319
#define LBRACE 320
#define RBRACE 321
#define COMMA 322
#define DOLLAR 323
#define COLON 324
#define SWITCH 325
#define CASE_TOK 326
#define DEFAULT_TOK 327
#define BREAK_TOK 328
#define CONTINUE_TOK 329
#define SIZEOF 330
#define UMINUS 331
#define LOWER_THAN_OTHERWISE 332

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 166 "parser.y"

    char str[256];
    struct { char place[128]; char type[20]; } expr;
    struct { int ts; int tl; int fs; int fl; }  bval;   /* true/false list as (start,len) */
    int ival;

#line 228 "y.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
