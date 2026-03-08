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
    BEGIN_TOK = 269,               /* BEGIN_TOK  */
    END_TOK = 270,                 /* END_TOK  */
    FUNC = 271,                    /* FUNC  */
    RET = 272,                     /* RET  */
    CALL = 273,                    /* CALL  */
    CONST_TOK = 274,               /* CONST_TOK  */
    INT_TYPE = 275,                /* INT_TYPE  */
    FLOAT_TYPE = 276,              /* FLOAT_TYPE  */
    CHAR_TYPE = 277,               /* CHAR_TYPE  */
    DOUBLE_TYPE = 278,             /* DOUBLE_TYPE  */
    LONG_TYPE = 279,               /* LONG_TYPE  */
    SHORT_TYPE = 280,              /* SHORT_TYPE  */
    VOID_TYPE = 281,               /* VOID_TYPE  */
    BOOL_TYPE = 282,               /* BOOL_TYPE  */
    PLUS = 283,                    /* PLUS  */
    MINUS = 284,                   /* MINUS  */
    MULT = 285,                    /* MULT  */
    DIV = 286,                     /* DIV  */
    MOD = 287,                     /* MOD  */
    PLUS_ASN = 288,                /* PLUS_ASN  */
    MINUS_ASN = 289,               /* MINUS_ASN  */
    MULT_ASN = 290,                /* MULT_ASN  */
    DIV_ASN = 291,                 /* DIV_ASN  */
    MOD_ASN = 292,                 /* MOD_ASN  */
    BAND_ASN = 293,                /* BAND_ASN  */
    BOR_ASN = 294,                 /* BOR_ASN  */
    INC = 295,                     /* INC  */
    DEC = 296,                     /* DEC  */
    BAND = 297,                    /* BAND  */
    BOR = 298,                     /* BOR  */
    BXOR = 299,                    /* BXOR  */
    BNOT = 300,                    /* BNOT  */
    LSHIFT = 301,                  /* LSHIFT  */
    RSHIFT = 302,                  /* RSHIFT  */
    AND = 303,                     /* AND  */
    OR = 304,                      /* OR  */
    NOT = 305,                     /* NOT  */
    LT = 306,                      /* LT  */
    GT = 307,                      /* GT  */
    LE = 308,                      /* LE  */
    GE = 309,                      /* GE  */
    EQ = 310,                      /* EQ  */
    NE = 311,                      /* NE  */
    LPAREN = 312,                  /* LPAREN  */
    RPAREN = 313,                  /* RPAREN  */
    LBRACKET = 314,                /* LBRACKET  */
    RBRACKET = 315,                /* RBRACKET  */
    LBRACE = 316,                  /* LBRACE  */
    RBRACE = 317,                  /* RBRACE  */
    COMMA = 318,                   /* COMMA  */
    DOLLAR = 319,                  /* DOLLAR  */
    COLON = 320,                   /* COLON  */
    SWITCH = 321,                  /* SWITCH  */
    CASE_TOK = 322,                /* CASE_TOK  */
    DEFAULT_TOK = 323,             /* DEFAULT_TOK  */
    BREAK_TOK = 324,               /* BREAK_TOK  */
    CONTINUE_TOK = 325,            /* CONTINUE_TOK  */
    SIZEOF = 326,                  /* SIZEOF  */
    UMINUS = 327,                  /* UMINUS  */
    LOWER_THAN_OTHERWISE = 328     /* LOWER_THAN_OTHERWISE  */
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
#define BEGIN_TOK 269
#define END_TOK 270
#define FUNC 271
#define RET 272
#define CALL 273
#define CONST_TOK 274
#define INT_TYPE 275
#define FLOAT_TYPE 276
#define CHAR_TYPE 277
#define DOUBLE_TYPE 278
#define LONG_TYPE 279
#define SHORT_TYPE 280
#define VOID_TYPE 281
#define BOOL_TYPE 282
#define PLUS 283
#define MINUS 284
#define MULT 285
#define DIV 286
#define MOD 287
#define PLUS_ASN 288
#define MINUS_ASN 289
#define MULT_ASN 290
#define DIV_ASN 291
#define MOD_ASN 292
#define BAND_ASN 293
#define BOR_ASN 294
#define INC 295
#define DEC 296
#define BAND 297
#define BOR 298
#define BXOR 299
#define BNOT 300
#define LSHIFT 301
#define RSHIFT 302
#define AND 303
#define OR 304
#define NOT 305
#define LT 306
#define GT 307
#define LE 308
#define GE 309
#define EQ 310
#define NE 311
#define LPAREN 312
#define RPAREN 313
#define LBRACKET 314
#define RBRACKET 315
#define LBRACE 316
#define RBRACE 317
#define COMMA 318
#define DOLLAR 319
#define COLON 320
#define SWITCH 321
#define CASE_TOK 322
#define DEFAULT_TOK 323
#define BREAK_TOK 324
#define CONTINUE_TOK 325
#define SIZEOF 326
#define UMINUS 327
#define LOWER_THAN_OTHERWISE 328

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 166 "parser.y"

    char str[256];
    struct { char place[128]; char type[20]; } expr;
    struct { int ts; int tl; int fs; int fl; }  bval;   /* true/false list as (start,len) */
    int ival;

#line 220 "y.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
