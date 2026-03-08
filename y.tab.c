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
#line 1 "parser.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>

void yyerror(const char *s);
int  yylex(void);
extern FILE *yyin;
extern int   yylineno;

/* ── TAC storage ───────────────────────────────────────────── */
#define MAX_CODE 8000
#define MAX_LINE  256
char imcode[MAX_CODE][MAX_LINE];
int  code = 0;
int  temp_count = 0;

void emit(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(imcode[code], MAX_LINE-1, fmt, ap);
    va_end(ap);
    code++;
}
int new_temp(void)  { return temp_count++; }
int new_label(void) { static int lc=0; return lc++; }

/* ── Backpatch lists stored as flat int arrays ─────────────── */
/* We keep ONE global patch table; each "list" is a range       */
#define MAX_PATCHES 4000
int patch_buf[MAX_PATCHES];   /* TAC line indices waiting for label */
int patch_n = 0;

/* A PList is just (start,len) into patch_buf */
typedef struct { int start; int len; } BPList;

BPList bp_make(int tac_line) {
    BPList r;
    r.start = patch_n;
    r.len   = 1;
    if(patch_n < MAX_PATCHES) patch_buf[patch_n++] = tac_line;
    return r;
}
BPList bp_merge(BPList a, BPList b) {
    /* b must immediately follow a in patch_buf (they do by construction) */
    BPList r; r.start = a.start; r.len = a.len + b.len;
    (void)b;
    return r;
}
void bp_patch(BPList p, int label) {
    char lbl[32]; int i;
    sprintf(lbl, "L%d", label);
    for(i = p.start; i < p.start + p.len; i++) {
        char *pos = strstr(imcode[patch_buf[i]], "goto ");
        if(pos) strcpy(pos+5, lbl);
    }
}

/* ── Symbol table: chained hash-map with scope chains ─────── */
#define TABLE_SIZE 211

typedef struct Entry {
    char  name[64], type[20], ret_type[20];
    int   is_array, array_size, is_const, is_func, scope;
    int   param_count;
    struct Entry *next;
} Entry;

typedef struct Env {
    Entry      *table[TABLE_SIZE];
    struct Env *parent;
    int         scope_id;
} Env;

typedef struct Param { char name[64]; char type[20]; struct Param *next; } Param;
typedef struct Func  { char name[64]; char ret[20];  int nparams;
                       Param *params; struct Func *next; } Func;

Env  *cur_env   = NULL;
Func *func_list = NULL;
int   scope_cnt = 0;
int   error_flag= 0;

unsigned int hfn(const char *s) {
    unsigned int h=5381; while(*s) h=((h<<5)+h)^(unsigned char)*s++; return h%TABLE_SIZE;
}
void push_scope(void) {
    Env *e=calloc(1,sizeof(Env)); e->parent=cur_env; e->scope_id=++scope_cnt; cur_env=e;
}
void pop_scope(void)  { if(cur_env&&cur_env->parent) cur_env=cur_env->parent; }

Entry *sym_get(const char *n) {
    Env *e; for(e=cur_env;e;e=e->parent){
        unsigned int h=hfn(n); Entry *p;
        for(p=e->table[h];p;p=p->next) if(!strcmp(p->name,n)) return p;
    } return NULL;
}
Entry *sym_put(const char *n,const char *t,int arr,int sz,int cn){
    unsigned int h=hfn(n); Entry *e=calloc(1,sizeof(Entry));
    strncpy(e->name,n,63); strncpy(e->type,t,19);
    e->is_array=arr; e->array_size=sz; e->is_const=cn;
    e->scope=cur_env->scope_id;
    e->next=cur_env->table[h]; cur_env->table[h]=e; return e;
}
Func *func_add(const char *n,const char *r){
    Func *f=calloc(1,sizeof(Func));
    strncpy(f->name,n,63); strncpy(f->ret,r,19);
    f->next=func_list; func_list=f; return f;
}
Func *func_get(const char *n){ Func *f; for(f=func_list;f;f=f->next) if(!strcmp(f->name,n)) return f; return NULL; }
void func_param(Func *f,const char *n,const char *t){
    Param *p=calloc(1,sizeof(Param));
    strncpy(p->name,n,63); strncpy(p->type,t,19);
    p->next=f->params; f->params=p; f->nparams++;
}

/* ── Type helpers ──────────────────────────────────────────── */
int type_rank(const char *t){
    if(!strcmp(t,"bool"))  return 0; if(!strcmp(t,"char"))  return 1;
    if(!strcmp(t,"short")) return 2; if(!strcmp(t,"int"))   return 3;
    if(!strcmp(t,"long"))  return 4; if(!strcmp(t,"float")) return 5;
    if(!strcmp(t,"double"))return 6; return 3;
}
const char *wider(const char *a,const char *b){ return type_rank(a)>=type_rank(b)?a:b; }

/* ── Constant folding ──────────────────────────────────────── */
int is_num(const char *s){
    int dot=0,dig=0; if(!s||!*s) return 0;
    if(*s=='-') s++;
    for(;*s;s++){ if(*s=='.'){ if(dot++) return 0; } else if(isdigit((unsigned char)*s)) dig++; else return 0; }
    return dig>0;
}
int fold(const char *a,char op,const char *b,char *out){
    double x,y,r;
    if(!is_num(a)||!is_num(b)) return 0;
    x=atof(a); y=atof(b);
    if(op=='+'){ r=x+y; } else if(op=='-'){ r=x-y; }
    else if(op=='*'){ r=x*y; }
    else if(op=='/'){ if(y==0) return 0; r=x/y; }
    else if(op=='%'){ if((long)y==0) return 0; r=(double)((long)x%(long)y); }
    else return 0;
    if(r==(long)r) sprintf(out,"%ld",(long)r); else sprintf(out,"%.6g",r);
    return 1;
}

/* ── Break/Continue stacks ────────────────────────────────── */
#define STK 64
int brk[STK]; int brtop=0;
int cnt[STK]; int cntop=0;
void push_brk(int l){ if(brtop<STK) brk[brtop++]=l; }
void push_cnt(int l){ if(cntop<STK) cnt[cntop++]=l; }
int  pop_brk(void)  { return brtop>0?brk[--brtop]:-1; }
int  pop_cnt(void)  { return cntop>0?cnt[--cntop]:-1; }

/* ── Globals ───────────────────────────────────────────────── */
char cur_func[64]     = "";
int  cur_argc         = 0;
char for_lhs[64]      = "";
char for_rhs[MAX_LINE]= "";


#line 235 "y.tab.c"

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

/* Use api.header.include to #include this header
   instead of duplicating it here.  */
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

#line 441 "y.tab.c"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_IDENTIFIER = 3,                 /* IDENTIFIER  */
  YYSYMBOL_NUMBER = 4,                     /* NUMBER  */
  YYSYMBOL_CHARLIT = 5,                    /* CHARLIT  */
  YYSYMBOL_STRING = 6,                     /* STRING  */
  YYSYMBOL_IS = 7,                         /* IS  */
  YYSYMBOL_SHOW = 8,                       /* SHOW  */
  YYSYMBOL_LOOP = 9,                       /* LOOP  */
  YYSYMBOL_REPEAT = 10,                    /* REPEAT  */
  YYSYMBOL_ITERATE = 11,                   /* ITERATE  */
  YYSYMBOL_WHEN = 12,                      /* WHEN  */
  YYSYMBOL_OTHERWISE = 13,                 /* OTHERWISE  */
  YYSYMBOL_BEGIN_TOK = 14,                 /* BEGIN_TOK  */
  YYSYMBOL_END_TOK = 15,                   /* END_TOK  */
  YYSYMBOL_FUNC = 16,                      /* FUNC  */
  YYSYMBOL_RET = 17,                       /* RET  */
  YYSYMBOL_CALL = 18,                      /* CALL  */
  YYSYMBOL_CONST_TOK = 19,                 /* CONST_TOK  */
  YYSYMBOL_INT_TYPE = 20,                  /* INT_TYPE  */
  YYSYMBOL_FLOAT_TYPE = 21,                /* FLOAT_TYPE  */
  YYSYMBOL_CHAR_TYPE = 22,                 /* CHAR_TYPE  */
  YYSYMBOL_DOUBLE_TYPE = 23,               /* DOUBLE_TYPE  */
  YYSYMBOL_LONG_TYPE = 24,                 /* LONG_TYPE  */
  YYSYMBOL_SHORT_TYPE = 25,                /* SHORT_TYPE  */
  YYSYMBOL_VOID_TYPE = 26,                 /* VOID_TYPE  */
  YYSYMBOL_BOOL_TYPE = 27,                 /* BOOL_TYPE  */
  YYSYMBOL_PLUS = 28,                      /* PLUS  */
  YYSYMBOL_MINUS = 29,                     /* MINUS  */
  YYSYMBOL_MULT = 30,                      /* MULT  */
  YYSYMBOL_DIV = 31,                       /* DIV  */
  YYSYMBOL_MOD = 32,                       /* MOD  */
  YYSYMBOL_PLUS_ASN = 33,                  /* PLUS_ASN  */
  YYSYMBOL_MINUS_ASN = 34,                 /* MINUS_ASN  */
  YYSYMBOL_MULT_ASN = 35,                  /* MULT_ASN  */
  YYSYMBOL_DIV_ASN = 36,                   /* DIV_ASN  */
  YYSYMBOL_MOD_ASN = 37,                   /* MOD_ASN  */
  YYSYMBOL_BAND_ASN = 38,                  /* BAND_ASN  */
  YYSYMBOL_BOR_ASN = 39,                   /* BOR_ASN  */
  YYSYMBOL_INC = 40,                       /* INC  */
  YYSYMBOL_DEC = 41,                       /* DEC  */
  YYSYMBOL_BAND = 42,                      /* BAND  */
  YYSYMBOL_BOR = 43,                       /* BOR  */
  YYSYMBOL_BXOR = 44,                      /* BXOR  */
  YYSYMBOL_BNOT = 45,                      /* BNOT  */
  YYSYMBOL_LSHIFT = 46,                    /* LSHIFT  */
  YYSYMBOL_RSHIFT = 47,                    /* RSHIFT  */
  YYSYMBOL_AND = 48,                       /* AND  */
  YYSYMBOL_OR = 49,                        /* OR  */
  YYSYMBOL_NOT = 50,                       /* NOT  */
  YYSYMBOL_LT = 51,                        /* LT  */
  YYSYMBOL_GT = 52,                        /* GT  */
  YYSYMBOL_LE = 53,                        /* LE  */
  YYSYMBOL_GE = 54,                        /* GE  */
  YYSYMBOL_EQ = 55,                        /* EQ  */
  YYSYMBOL_NE = 56,                        /* NE  */
  YYSYMBOL_LPAREN = 57,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 58,                    /* RPAREN  */
  YYSYMBOL_LBRACKET = 59,                  /* LBRACKET  */
  YYSYMBOL_RBRACKET = 60,                  /* RBRACKET  */
  YYSYMBOL_LBRACE = 61,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 62,                    /* RBRACE  */
  YYSYMBOL_COMMA = 63,                     /* COMMA  */
  YYSYMBOL_DOLLAR = 64,                    /* DOLLAR  */
  YYSYMBOL_COLON = 65,                     /* COLON  */
  YYSYMBOL_SWITCH = 66,                    /* SWITCH  */
  YYSYMBOL_CASE_TOK = 67,                  /* CASE_TOK  */
  YYSYMBOL_DEFAULT_TOK = 68,               /* DEFAULT_TOK  */
  YYSYMBOL_BREAK_TOK = 69,                 /* BREAK_TOK  */
  YYSYMBOL_CONTINUE_TOK = 70,              /* CONTINUE_TOK  */
  YYSYMBOL_SIZEOF = 71,                    /* SIZEOF  */
  YYSYMBOL_UMINUS = 72,                    /* UMINUS  */
  YYSYMBOL_LOWER_THAN_OTHERWISE = 73,      /* LOWER_THAN_OTHERWISE  */
  YYSYMBOL_YYACCEPT = 74,                  /* $accept  */
  YYSYMBOL_PROGRAM = 75,                   /* PROGRAM  */
  YYSYMBOL_STMTLIST = 76,                  /* STMTLIST  */
  YYSYMBOL_STMT = 77,                      /* STMT  */
  YYSYMBOL_DTYPE = 78,                     /* DTYPE  */
  YYSYMBOL_DECL_STMT = 79,                 /* DECL_STMT  */
  YYSYMBOL_INITLIST = 80,                  /* INITLIST  */
  YYSYMBOL_ASSIGN_STMT = 81,               /* ASSIGN_STMT  */
  YYSYMBOL_SHOW_STMT = 82,                 /* SHOW_STMT  */
  YYSYMBOL_BOOLEXPR = 83,                  /* BOOLEXPR  */
  YYSYMBOL_MARKER = 84,                    /* MARKER  */
  YYSYMBOL_IF_OPEN = 85,                   /* IF_OPEN  */
  YYSYMBOL_IF_STMT = 86,                   /* IF_STMT  */
  YYSYMBOL_87_1 = 87,                      /* $@1  */
  YYSYMBOL_LOOP_STMT = 88,                 /* LOOP_STMT  */
  YYSYMBOL_89_2 = 89,                      /* $@2  */
  YYSYMBOL_90_3 = 90,                      /* $@3  */
  YYSYMBOL_DOWHILE_STMT = 91,              /* DOWHILE_STMT  */
  YYSYMBOL_92_4 = 92,                      /* $@4  */
  YYSYMBOL_FOR_STMT = 93,                  /* FOR_STMT  */
  YYSYMBOL_94_5 = 94,                      /* $@5  */
  YYSYMBOL_FOR_STEP = 95,                  /* FOR_STEP  */
  YYSYMBOL_SWITCH_STMT = 96,               /* SWITCH_STMT  */
  YYSYMBOL_97_6 = 97,                      /* $@6  */
  YYSYMBOL_CASELIST = 98,                  /* CASELIST  */
  YYSYMBOL_CASE_ITEM = 99,                 /* CASE_ITEM  */
  YYSYMBOL_100_7 = 100,                    /* $@7  */
  YYSYMBOL_101_8 = 101,                    /* $@8  */
  YYSYMBOL_BREAK_STMT = 102,               /* BREAK_STMT  */
  YYSYMBOL_CONTINUE_STMT = 103,            /* CONTINUE_STMT  */
  YYSYMBOL_FUNC_DECL = 104,                /* FUNC_DECL  */
  YYSYMBOL_105_9 = 105,                    /* $@9  */
  YYSYMBOL_PLIST = 106,                    /* PLIST  */
  YYSYMBOL_PARAM = 107,                    /* PARAM  */
  YYSYMBOL_RET_STMT = 108,                 /* RET_STMT  */
  YYSYMBOL_CALL_STMT = 109,                /* CALL_STMT  */
  YYSYMBOL_110_10 = 110,                   /* $@10  */
  YYSYMBOL_ARGLIST = 111,                  /* ARGLIST  */
  YYSYMBOL_EXPR = 112,                     /* EXPR  */
  YYSYMBOL_TERM = 113,                     /* TERM  */
  YYSYMBOL_FACTOR = 114,                   /* FACTOR  */
  YYSYMBOL_115_11 = 115                    /* $@11  */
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
typedef yytype_int16 yy_state_t;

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

#if !defined yyoverflow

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
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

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
#define YYFINAL  77
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   960

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  74
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  42
/* YYNRULES -- Number of rules.  */
#define YYNRULES  123
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  286

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   328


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
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   211,   211,   212,   212,   215,   215,   215,   216,   216,
     216,   216,   216,   217,   217,   217,   217,   217,   218,   223,
     224,   225,   226,   227,   228,   229,   230,   235,   237,   239,
     241,   243,   247,   248,   253,   258,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   274,   275,   280,   282,   284,
     286,   288,   290,   292,   301,   310,   312,   315,   319,   327,
     334,   333,   345,   347,   344,   361,   360,   378,   373,   394,
     401,   400,   406,   406,   408,   408,   409,   409,   414,   420,
     429,   428,   435,   435,   435,   438,   447,   448,   453,   453,
     462,   463,   464,   469,   474,   479,   482,   485,   488,   491,
     494,   497,   500,   503,   507,   512,   517,   520,   523,   526,
     529,   532,   535,   539,   541,   543,   548,   553,   556,   559,
     562,   563,   569,   569
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "IDENTIFIER", "NUMBER",
  "CHARLIT", "STRING", "IS", "SHOW", "LOOP", "REPEAT", "ITERATE", "WHEN",
  "OTHERWISE", "BEGIN_TOK", "END_TOK", "FUNC", "RET", "CALL", "CONST_TOK",
  "INT_TYPE", "FLOAT_TYPE", "CHAR_TYPE", "DOUBLE_TYPE", "LONG_TYPE",
  "SHORT_TYPE", "VOID_TYPE", "BOOL_TYPE", "PLUS", "MINUS", "MULT", "DIV",
  "MOD", "PLUS_ASN", "MINUS_ASN", "MULT_ASN", "DIV_ASN", "MOD_ASN",
  "BAND_ASN", "BOR_ASN", "INC", "DEC", "BAND", "BOR", "BXOR", "BNOT",
  "LSHIFT", "RSHIFT", "AND", "OR", "NOT", "LT", "GT", "LE", "GE", "EQ",
  "NE", "LPAREN", "RPAREN", "LBRACKET", "RBRACKET", "LBRACE", "RBRACE",
  "COMMA", "DOLLAR", "COLON", "SWITCH", "CASE_TOK", "DEFAULT_TOK",
  "BREAK_TOK", "CONTINUE_TOK", "SIZEOF", "UMINUS", "LOWER_THAN_OTHERWISE",
  "$accept", "PROGRAM", "STMTLIST", "STMT", "DTYPE", "DECL_STMT",
  "INITLIST", "ASSIGN_STMT", "SHOW_STMT", "BOOLEXPR", "MARKER", "IF_OPEN",
  "IF_STMT", "$@1", "LOOP_STMT", "$@2", "$@3", "DOWHILE_STMT", "$@4",
  "FOR_STMT", "$@5", "FOR_STEP", "SWITCH_STMT", "$@6", "CASELIST",
  "CASE_ITEM", "$@7", "$@8", "BREAK_STMT", "CONTINUE_STMT", "FUNC_DECL",
  "$@9", "PLIST", "PARAM", "RET_STMT", "CALL_STMT", "$@10", "ARGLIST",
  "EXPR", "TERM", "FACTOR", "$@11", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-85)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-120)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     546,   -59,   279,   -27,   -15,   -85,    -5,     3,   308,   114,
      12,   308,   -85,   -85,   -85,   -85,   -85,   -85,   -85,   -85,
       9,    -8,     4,    76,    61,   -85,    93,   -85,   -85,   -85,
     546,   -85,   -85,   -85,   -85,   -85,   -85,   -85,   -85,   -85,
     -85,   -85,   162,   162,   162,   162,   162,   162,   162,   162,
      37,    48,   162,   152,   -85,    99,   113,   338,   118,    64,
     -85,   -85,   125,   162,   162,   162,   162,   -85,    72,   532,
     898,   -85,    77,   130,   162,   -85,   -85,   -85,   -85,    -6,
     354,   577,   591,   608,   622,   639,   653,   670,   684,   -85,
     -85,   763,    78,   792,   338,   546,   128,   338,   338,   -31,
     854,   -85,   162,    81,   -85,   -85,   -85,   805,   137,   162,
     162,   162,   162,   162,   162,   162,   162,   162,   162,   -85,
     162,   162,   162,   162,   162,   162,   162,   162,   -85,   134,
     823,   162,   138,   -85,   133,   -85,   -85,   -85,   -85,   -85,
     -85,   -85,   -85,   154,    98,   108,   -29,   381,   162,   -85,
     105,    42,   836,   -85,   -85,   159,   162,   162,   162,   162,
     162,   162,   117,   776,   -85,   -85,   121,   898,   898,   293,
     883,    17,    17,    17,    17,    -3,    -3,   -85,   -85,   -85,
     -85,   -85,   -85,   -85,   -85,   162,   162,   161,   701,   123,
     170,   162,   -85,   -85,   172,   178,   715,   -85,   338,   338,
     -85,   -17,    96,   140,   167,   896,   904,   308,   -85,   162,
     -85,   -42,   867,   732,   -85,   -85,    -1,   -85,   746,   -85,
     135,   338,   -85,   142,   190,   -35,   -85,    34,   141,   162,
     -85,   -13,   149,   -85,   546,   -85,   546,   338,   -40,   -85,
     180,   308,   -85,   -85,   867,   195,   136,     7,   -85,   162,
     418,   445,    62,   208,   546,   -85,   148,   -85,   -85,   -85,
      32,   867,   -85,   -85,   150,   210,   160,   482,   -85,   546,
     157,   162,   -85,   162,   -85,   -85,   546,   257,   -85,   867,
     867,   213,   284,   546,   509,   -85
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     0,     0,    65,     0,     0,     0,     0,
       0,     0,    19,    20,    21,    22,    23,    24,    25,    26,
       0,     0,     0,     0,     0,     4,     0,     5,     6,     7,
       0,     8,     9,    10,    11,    12,    15,    16,    13,    14,
      17,    18,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    62,     0,     0,     0,     0,   115,
     113,   114,     0,     0,     0,     0,     0,    87,     0,     0,
     103,   112,     0,     0,     0,    78,    79,     1,     3,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    43,
      44,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    80,     0,     0,   117,   118,   119,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    86,
       0,     0,     0,     0,     0,     0,     0,     0,    88,     0,
       0,     0,     0,    29,    59,    34,    36,    37,    38,    39,
      40,    41,    42,     0,     0,     0,     0,     0,     0,    55,
     112,     0,     0,    57,    57,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   122,   120,     0,    93,    94,    95,
      96,    97,    98,    99,   100,   101,   102,   104,   105,   106,
     109,   110,   111,   107,   108,    92,     0,     0,     0,     0,
       0,     0,    46,    45,     0,     0,     0,    56,     0,     0,
      58,    97,    98,    99,   100,    51,    52,    84,   116,    92,
     121,     0,    91,     0,    70,    27,     0,    60,     0,    63,
       0,     0,    53,    54,     0,     0,    83,     0,     0,     0,
      28,     0,     0,    30,     0,    35,     0,     0,     0,    85,
       0,     0,   123,    89,    90,     0,     0,     0,    73,     0,
       0,     0,     0,     0,     0,    82,     0,    76,    71,    72,
       0,    33,    61,    64,     0,     0,     0,     0,    74,     0,
       0,     0,    66,     0,    67,    81,     0,     0,    31,    32,
      69,     0,     0,     0,     0,    68
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
     -85,   -85,   -28,   -21,    -4,   -85,   -85,   -85,   -85,   -84,
      68,   -85,   -85,   -85,   -85,   -85,   -85,   -85,   -85,   -85,
     -85,   -85,   -85,   -85,   -85,   -23,   -85,   -85,   -85,   -85,
     -85,   -85,   -85,    -7,   -85,   -85,   -85,    19,    -9,   -11,
     477,   -85
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,    23,    24,    25,    26,    27,   260,    28,    29,    99,
     198,    30,    31,   234,    32,    94,   236,    33,    55,    34,
     281,   266,    35,   231,   247,   248,   276,   269,    36,    37,
      38,   162,   225,   226,    39,    40,   185,   211,   100,    70,
      71,   209
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      69,   131,    80,    78,    58,    41,   232,    73,   153,   154,
     146,   109,   110,   149,   151,    72,   228,   153,   154,   153,
     154,   229,   258,   240,   253,   109,   110,   155,   241,   194,
      53,   -47,   -47,    81,    82,    83,    84,    85,    86,    87,
      88,   -47,    54,    91,    93,   109,   110,   -47,   113,   114,
     115,   116,    56,   132,   245,   246,    75,   107,   133,    78,
      57,    -2,     1,   233,     2,   130,    74,   147,    76,     3,
       4,     5,     6,     7,   245,   246,    77,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,   152,
     153,   154,   242,   163,   270,   271,    79,   229,   167,   168,
     197,    89,   169,   170,   171,   172,   173,   174,   175,   176,
     153,   154,    90,    95,   222,   223,    96,    59,    60,    61,
     264,   101,   188,   102,   109,   110,    78,    20,   103,   108,
      21,    22,    62,   129,   128,   148,   144,   238,   164,   196,
     166,   186,   189,    63,   -48,   -48,   190,   201,   202,   203,
     204,   205,   206,   252,   -48,    59,    60,    61,    92,    64,
     -48,   191,   192,  -119,    65,    59,    60,    61,   109,   110,
      62,    66,   193,   200,   207,   214,   212,   213,    67,   210,
      62,    63,   218,   216,   217,    68,   219,   220,   -49,   -49,
     153,    63,   237,   239,   254,   109,   110,    64,   -49,   256,
     212,   257,    65,   224,   -49,   243,   250,    64,   251,    66,
     249,   265,    65,   268,   272,   -50,   -50,   273,   274,    66,
     244,   278,   199,    68,   259,   -50,   267,   283,   227,    78,
      78,   -50,     0,    68,   255,     0,     0,   224,     0,     0,
     261,   277,     0,     0,     0,     0,    78,     0,   282,     0,
       0,     0,     0,     0,     0,   284,    78,     0,     1,     0,
       2,    78,   279,    78,   280,     3,     4,     5,     6,     7,
       0,     0,   -77,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,     1,    42,     2,     0,     0,
       0,     0,     3,     4,     5,     6,     7,     0,     0,   -75,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    43,    44,    45,    46,    47,    48,    49,    50,
      51,   109,   110,    20,   -77,   -77,    21,    22,    12,    13,
      14,    15,    16,    17,    18,    19,     0,     0,    52,     0,
       0,    59,    60,    61,   113,   114,   115,   116,   117,   118,
      20,   -75,   -75,    21,    22,     1,    62,     2,     0,     0,
       0,     0,     3,     4,     5,     6,     7,    63,     0,   134,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,     1,    64,     2,     0,     0,     0,    97,     3,
       4,     5,     6,     7,     0,    98,   195,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    68,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     1,
      20,     2,     0,    21,    22,     0,     3,     4,     5,     6,
       7,     0,     0,   262,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,     1,    20,     2,     0,
      21,    22,     0,     3,     4,     5,     6,     7,     0,     0,
     263,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     1,    20,     2,     0,    21,    22,     0,
       3,     4,     5,     6,     7,     0,     0,   275,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
       1,    20,     2,     0,    21,    22,     0,     3,     4,     5,
       6,     7,     0,     0,   285,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,     0,     0,     0,
     104,   105,   106,     0,     0,     0,     0,     1,    20,     2,
       0,    21,    22,     0,     3,     4,     5,     6,     7,     0,
     109,   110,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,   150,    20,     0,     0,    21,    22,
     111,   112,     0,   113,   114,   115,   116,   117,   118,     0,
       0,     0,     0,     0,     0,     0,   119,   177,   178,   179,
     180,   181,   182,   183,   184,   109,   110,     0,     0,     0,
       0,     0,    20,     0,     0,    21,    22,     0,     0,   109,
     110,     0,     0,     0,     0,   111,   112,     0,   113,   114,
     115,   116,   117,   118,     0,     0,   109,   110,     0,   111,
     112,   135,   113,   114,   115,   116,   117,   118,     0,     0,
     109,   110,     0,     0,     0,   136,   111,   112,     0,   113,
     114,   115,   116,   117,   118,     0,     0,   109,   110,     0,
     111,   112,   137,   113,   114,   115,   116,   117,   118,     0,
       0,   109,   110,     0,     0,     0,   138,   111,   112,     0,
     113,   114,   115,   116,   117,   118,     0,     0,   109,   110,
       0,   111,   112,   139,   113,   114,   115,   116,   117,   118,
       0,     0,   109,   110,     0,     0,     0,   140,   111,   112,
       0,   113,   114,   115,   116,   117,   118,     0,     0,   109,
     110,     0,   111,   112,   141,   113,   114,   115,   116,   117,
     118,     0,     0,   109,   110,     0,     0,     0,   142,   111,
     112,     0,   113,   114,   115,   116,   117,   118,     0,     0,
     109,   110,     0,   111,   112,   215,   113,   114,   115,   116,
     117,   118,     0,     0,   109,   110,     0,     0,     0,   221,
     111,   112,     0,   113,   114,   115,   116,   117,   118,     0,
       0,   109,   110,     0,   111,   112,   230,   113,   114,   115,
     116,   117,   118,     0,   109,   110,     0,     0,     0,     0,
     235,   111,   112,     0,   113,   114,   115,   116,   117,   118,
     109,   110,     0,   143,   111,   112,     0,   113,   114,   115,
     116,   117,   118,   109,   110,     0,   208,     0,     0,     0,
     111,   112,     0,   113,   114,   115,   116,   117,   118,     0,
     145,   109,   110,   111,   112,     0,   113,   114,   115,   116,
     117,   118,     0,   165,   109,   110,     0,     0,     0,     0,
       0,   111,   112,     0,   113,   114,   115,   116,   117,   118,
       0,   187,   109,   110,   111,   112,     0,   156,   157,   158,
     159,   160,   161,     0,   165,   109,   110,     0,     0,     0,
       0,     0,   111,   112,     0,   156,   157,   158,   159,   160,
     161,   109,   110,     0,     0,   111,   112,     0,   113,   114,
     115,   116,   117,   118,   109,   110,     0,     0,   120,   121,
     122,   111,   109,   110,   113,   114,   115,   116,   117,   118,
     123,   124,   125,     0,   126,   127,     0,   113,   114,   115,
     116,  -101,  -101,     0,     0,   113,   114,   115,   116,  -102,
    -102
};

static const yytype_int16 yycheck[] =
{
       9,     7,    30,    24,     8,    64,     7,    11,    48,    49,
      94,    28,    29,    97,    98,     3,    58,    48,    49,    48,
      49,    63,    15,    58,    64,    28,    29,    58,    63,    58,
      57,    48,    49,    42,    43,    44,    45,    46,    47,    48,
      49,    58,    57,    52,    53,    28,    29,    64,    51,    52,
      53,    54,    57,    59,    67,    68,    64,    66,    64,    80,
      57,     0,     1,    64,     3,    74,    57,    95,    64,     8,
       9,    10,    11,    12,    67,    68,     0,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    98,
      48,    49,    58,   102,    62,    63,     3,    63,   109,   110,
      58,    64,   111,   112,   113,   114,   115,   116,   117,   118,
      48,    49,    64,    14,   198,   199,     3,     3,     4,     5,
      58,     3,   131,    59,    28,    29,   147,    66,     3,    57,
      69,    70,    18,     3,    57,     7,    58,   221,    57,   148,
       3,     7,     4,    29,    48,    49,    13,   156,   157,   158,
     159,   160,   161,   237,    58,     3,     4,     5,     6,    45,
      64,     7,    64,    58,    50,     3,     4,     5,    28,    29,
      18,    57,    64,    14,    57,    14,   185,   186,    64,    58,
      18,    29,   191,    60,    14,    71,    14,     9,    48,    49,
      48,    29,    57,     3,    14,    28,    29,    45,    58,     4,
     209,    65,    50,   207,    64,    64,   234,    45,   236,    57,
      61,     3,    50,    65,    64,    48,    49,     7,    58,    57,
     229,    64,   154,    71,   247,    58,   254,    14,   209,   250,
     251,    64,    -1,    71,   241,    -1,    -1,   241,    -1,    -1,
     249,   269,    -1,    -1,    -1,    -1,   267,    -1,   276,    -1,
      -1,    -1,    -1,    -1,    -1,   283,   277,    -1,     1,    -1,
       3,   282,   271,   284,   273,     8,     9,    10,    11,    12,
      -1,    -1,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    27,     1,     7,     3,    -1,    -1,
      -1,    -1,     8,     9,    10,    11,    12,    -1,    -1,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    28,    29,    66,    67,    68,    69,    70,    20,    21,
      22,    23,    24,    25,    26,    27,    -1,    -1,    59,    -1,
      -1,     3,     4,     5,    51,    52,    53,    54,    55,    56,
      66,    67,    68,    69,    70,     1,    18,     3,    -1,    -1,
      -1,    -1,     8,     9,    10,    11,    12,    29,    -1,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,     1,    45,     3,    -1,    -1,    -1,    50,     8,
       9,    10,    11,    12,    -1,    57,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    71,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     1,
      66,     3,    -1,    69,    70,    -1,     8,     9,    10,    11,
      12,    -1,    -1,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    27,     1,    66,     3,    -1,
      69,    70,    -1,     8,     9,    10,    11,    12,    -1,    -1,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     1,    66,     3,    -1,    69,    70,    -1,
       8,     9,    10,    11,    12,    -1,    -1,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    27,
       1,    66,     3,    -1,    69,    70,    -1,     8,     9,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    -1,    -1,    -1,
      63,    64,    65,    -1,    -1,    -1,    -1,     1,    66,     3,
      -1,    69,    70,    -1,     8,     9,    10,    11,    12,    -1,
      28,    29,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    97,    66,    -1,    -1,    69,    70,
      48,    49,    -1,    51,    52,    53,    54,    55,    56,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    64,   120,   121,   122,
     123,   124,   125,   126,   127,    28,    29,    -1,    -1,    -1,
      -1,    -1,    66,    -1,    -1,    69,    70,    -1,    -1,    28,
      29,    -1,    -1,    -1,    -1,    48,    49,    -1,    51,    52,
      53,    54,    55,    56,    -1,    -1,    28,    29,    -1,    48,
      49,    64,    51,    52,    53,    54,    55,    56,    -1,    -1,
      28,    29,    -1,    -1,    -1,    64,    48,    49,    -1,    51,
      52,    53,    54,    55,    56,    -1,    -1,    28,    29,    -1,
      48,    49,    64,    51,    52,    53,    54,    55,    56,    -1,
      -1,    28,    29,    -1,    -1,    -1,    64,    48,    49,    -1,
      51,    52,    53,    54,    55,    56,    -1,    -1,    28,    29,
      -1,    48,    49,    64,    51,    52,    53,    54,    55,    56,
      -1,    -1,    28,    29,    -1,    -1,    -1,    64,    48,    49,
      -1,    51,    52,    53,    54,    55,    56,    -1,    -1,    28,
      29,    -1,    48,    49,    64,    51,    52,    53,    54,    55,
      56,    -1,    -1,    28,    29,    -1,    -1,    -1,    64,    48,
      49,    -1,    51,    52,    53,    54,    55,    56,    -1,    -1,
      28,    29,    -1,    48,    49,    64,    51,    52,    53,    54,
      55,    56,    -1,    -1,    28,    29,    -1,    -1,    -1,    64,
      48,    49,    -1,    51,    52,    53,    54,    55,    56,    -1,
      -1,    28,    29,    -1,    48,    49,    64,    51,    52,    53,
      54,    55,    56,    -1,    28,    29,    -1,    -1,    -1,    -1,
      64,    48,    49,    -1,    51,    52,    53,    54,    55,    56,
      28,    29,    -1,    60,    48,    49,    -1,    51,    52,    53,
      54,    55,    56,    28,    29,    -1,    60,    -1,    -1,    -1,
      48,    49,    -1,    51,    52,    53,    54,    55,    56,    -1,
      58,    28,    29,    48,    49,    -1,    51,    52,    53,    54,
      55,    56,    -1,    58,    28,    29,    -1,    -1,    -1,    -1,
      -1,    48,    49,    -1,    51,    52,    53,    54,    55,    56,
      -1,    58,    28,    29,    48,    49,    -1,    51,    52,    53,
      54,    55,    56,    -1,    58,    28,    29,    -1,    -1,    -1,
      -1,    -1,    48,    49,    -1,    51,    52,    53,    54,    55,
      56,    28,    29,    -1,    -1,    48,    49,    -1,    51,    52,
      53,    54,    55,    56,    28,    29,    -1,    -1,    30,    31,
      32,    48,    28,    29,    51,    52,    53,    54,    55,    56,
      42,    43,    44,    -1,    46,    47,    -1,    51,    52,    53,
      54,    55,    56,    -1,    -1,    51,    52,    53,    54,    55,
      56
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     1,     3,     8,     9,    10,    11,    12,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    27,
      66,    69,    70,    75,    76,    77,    78,    79,    81,    82,
      85,    86,    88,    91,    93,    96,   102,   103,   104,   108,
     109,    64,     7,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    59,    57,    57,    92,    57,    57,    78,     3,
       4,     5,    18,    29,    45,    50,    57,    64,    71,   112,
     113,   114,     3,    78,    57,    64,    64,     0,    77,     3,
      76,   112,   112,   112,   112,   112,   112,   112,   112,    64,
      64,   112,     6,   112,    89,    14,     3,    50,    57,    83,
     112,     3,    59,     3,   114,   114,   114,   112,    57,    28,
      29,    48,    49,    51,    52,    53,    54,    55,    56,    64,
      30,    31,    32,    42,    43,    44,    46,    47,    57,     3,
     112,     7,    59,    64,    15,    64,    64,    64,    64,    64,
      64,    64,    64,    60,    58,    58,    83,    76,     7,    83,
     114,    83,   112,    48,    49,    58,    51,    52,    53,    54,
      55,    56,   105,   112,    57,    58,     3,   113,   113,   112,
     112,   112,   112,   112,   112,   112,   112,   114,   114,   114,
     114,   114,   114,   114,   114,   110,     7,    58,   112,     4,
      13,     7,    64,    64,    58,    15,   112,    58,    84,    84,
      14,   112,   112,   112,   112,   112,   112,    57,    60,   115,
      58,   111,   112,   112,    14,    64,    60,    14,   112,    14,
       9,    64,    83,    83,    78,   106,   107,   111,    58,    63,
      64,    97,     7,    64,    87,    64,    90,    57,    83,     3,
      58,    63,    58,    64,   112,    67,    68,    98,    99,    61,
      76,    76,    83,    64,    14,   107,     4,    65,    15,    99,
      80,   112,    15,    15,    58,     3,    95,    76,    65,   101,
      62,    63,    64,     7,    58,    15,   100,    76,    64,   112,
     112,    94,    76,    14,    76,    15
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    74,    75,    76,    76,    77,    77,    77,    77,    77,
      77,    77,    77,    77,    77,    77,    77,    77,    77,    78,
      78,    78,    78,    78,    78,    78,    78,    79,    79,    79,
      79,    79,    80,    80,    81,    81,    81,    81,    81,    81,
      81,    81,    81,    81,    81,    82,    82,    83,    83,    83,
      83,    83,    83,    83,    83,    83,    83,    84,    85,    86,
      87,    86,    89,    90,    88,    92,    91,    94,    93,    95,
      97,    96,    98,    98,   100,    99,   101,    99,   102,   103,
     105,   104,   106,   106,   106,   107,   108,   108,   110,   109,
     111,   111,   111,   112,   112,   112,   112,   112,   112,   112,
     112,   112,   112,   112,   113,   113,   113,   113,   113,   113,
     113,   113,   113,   114,   114,   114,   114,   114,   114,   114,
     114,   114,   115,   114
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     5,     6,     3,
       6,    10,     3,     1,     4,     7,     4,     4,     4,     4,
       4,     4,     4,     3,     3,     5,     5,     3,     3,     3,
       3,     3,     3,     4,     4,     2,     3,     0,     5,     3,
       0,     8,     0,     0,     9,     0,    10,     0,    14,     3,
       0,     8,     2,     1,     0,     5,     0,     4,     2,     2,
       0,    10,     3,     1,     0,     2,     3,     2,     0,     7,
       3,     1,     0,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     1,     3,     3,     3,     3,     3,     3,
       3,     3,     1,     1,     1,     1,     4,     2,     2,     2,
       3,     4,     0,     6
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




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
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
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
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
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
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






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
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

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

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

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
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
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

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


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 18: /* STMT: error DOLLAR  */
#line 218 "parser.y"
                   { yyerrok; }
#line 1864 "y.tab.c"
    break;

  case 19: /* DTYPE: INT_TYPE  */
#line 223 "parser.y"
                  { strcpy((yyval.str),"int");    }
#line 1870 "y.tab.c"
    break;

  case 20: /* DTYPE: FLOAT_TYPE  */
#line 224 "parser.y"
                  { strcpy((yyval.str),"float");  }
#line 1876 "y.tab.c"
    break;

  case 21: /* DTYPE: CHAR_TYPE  */
#line 225 "parser.y"
                  { strcpy((yyval.str),"char");   }
#line 1882 "y.tab.c"
    break;

  case 22: /* DTYPE: DOUBLE_TYPE  */
#line 226 "parser.y"
                  { strcpy((yyval.str),"double"); }
#line 1888 "y.tab.c"
    break;

  case 23: /* DTYPE: LONG_TYPE  */
#line 227 "parser.y"
                  { strcpy((yyval.str),"long");   }
#line 1894 "y.tab.c"
    break;

  case 24: /* DTYPE: SHORT_TYPE  */
#line 228 "parser.y"
                  { strcpy((yyval.str),"short");  }
#line 1900 "y.tab.c"
    break;

  case 25: /* DTYPE: VOID_TYPE  */
#line 229 "parser.y"
                  { strcpy((yyval.str),"void");   }
#line 1906 "y.tab.c"
    break;

  case 26: /* DTYPE: BOOL_TYPE  */
#line 230 "parser.y"
                  { strcpy((yyval.str),"bool");   }
#line 1912 "y.tab.c"
    break;

  case 27: /* DECL_STMT: DTYPE IDENTIFIER IS EXPR DOLLAR  */
#line 236 "parser.y"
        { sym_put((yyvsp[-3].str),(yyvsp[-4].str),0,0,0); emit("%s = %s",(yyvsp[-3].str),(yyvsp[-1].expr).place); }
#line 1918 "y.tab.c"
    break;

  case 28: /* DECL_STMT: CONST_TOK DTYPE IDENTIFIER IS EXPR DOLLAR  */
#line 238 "parser.y"
        { sym_put((yyvsp[-3].str),(yyvsp[-4].str),0,0,1); emit("%s = %s",(yyvsp[-3].str),(yyvsp[-1].expr).place); }
#line 1924 "y.tab.c"
    break;

  case 29: /* DECL_STMT: DTYPE IDENTIFIER DOLLAR  */
#line 240 "parser.y"
        { sym_put((yyvsp[-1].str),(yyvsp[-2].str),0,0,0); }
#line 1930 "y.tab.c"
    break;

  case 30: /* DECL_STMT: DTYPE IDENTIFIER LBRACKET NUMBER RBRACKET DOLLAR  */
#line 242 "parser.y"
        { sym_put((yyvsp[-4].str),(yyvsp[-5].str),1,atoi((yyvsp[-2].str)),0); emit("alloc %s[%s]",(yyvsp[-4].str),(yyvsp[-2].str)); }
#line 1936 "y.tab.c"
    break;

  case 31: /* DECL_STMT: DTYPE IDENTIFIER LBRACKET NUMBER RBRACKET IS LBRACE INITLIST RBRACE DOLLAR  */
#line 244 "parser.y"
        { sym_put((yyvsp[-8].str),(yyvsp[-9].str),1,atoi((yyvsp[-6].str)),0); emit("alloc %s[%s]",(yyvsp[-8].str),(yyvsp[-6].str)); }
#line 1942 "y.tab.c"
    break;

  case 32: /* INITLIST: INITLIST COMMA EXPR  */
#line 247 "parser.y"
                               { emit("init_val %s",(yyvsp[0].expr).place); }
#line 1948 "y.tab.c"
    break;

  case 33: /* INITLIST: EXPR  */
#line 248 "parser.y"
                                { emit("init_val %s",(yyvsp[0].expr).place); }
#line 1954 "y.tab.c"
    break;

  case 34: /* ASSIGN_STMT: IDENTIFIER IS EXPR DOLLAR  */
#line 254 "parser.y"
        { Entry *e=sym_get((yyvsp[-3].str));
          if(!e){fprintf(stderr,"Err: '%s' undeclared line %d\n",(yyvsp[-3].str),yylineno);error_flag=1;}
          else if(e->is_const){fprintf(stderr,"Err: '%s' is const line %d\n",(yyvsp[-3].str),yylineno);error_flag=1;}
          emit("%s = %s",(yyvsp[-3].str),(yyvsp[-1].expr).place); }
#line 1963 "y.tab.c"
    break;

  case 35: /* ASSIGN_STMT: IDENTIFIER LBRACKET EXPR RBRACKET IS EXPR DOLLAR  */
#line 259 "parser.y"
        { if(!sym_get((yyvsp[-6].str))){fprintf(stderr,"Err: '%s' undeclared line %d\n",(yyvsp[-6].str),yylineno);error_flag=1;}
          emit("%s[%s] = %s",(yyvsp[-6].str),(yyvsp[-4].expr).place,(yyvsp[-1].expr).place); }
#line 1970 "y.tab.c"
    break;

  case 36: /* ASSIGN_STMT: IDENTIFIER PLUS_ASN EXPR DOLLAR  */
#line 261 "parser.y"
                                       { emit("%s = %s + %s",(yyvsp[-3].str),(yyvsp[-3].str),(yyvsp[-1].expr).place); }
#line 1976 "y.tab.c"
    break;

  case 37: /* ASSIGN_STMT: IDENTIFIER MINUS_ASN EXPR DOLLAR  */
#line 262 "parser.y"
                                       { emit("%s = %s - %s",(yyvsp[-3].str),(yyvsp[-3].str),(yyvsp[-1].expr).place); }
#line 1982 "y.tab.c"
    break;

  case 38: /* ASSIGN_STMT: IDENTIFIER MULT_ASN EXPR DOLLAR  */
#line 263 "parser.y"
                                       { emit("%s = %s * %s",(yyvsp[-3].str),(yyvsp[-3].str),(yyvsp[-1].expr).place); }
#line 1988 "y.tab.c"
    break;

  case 39: /* ASSIGN_STMT: IDENTIFIER DIV_ASN EXPR DOLLAR  */
#line 264 "parser.y"
                                       { emit("%s = %s / %s",(yyvsp[-3].str),(yyvsp[-3].str),(yyvsp[-1].expr).place); }
#line 1994 "y.tab.c"
    break;

  case 40: /* ASSIGN_STMT: IDENTIFIER MOD_ASN EXPR DOLLAR  */
#line 265 "parser.y"
                                       { emit("%s = %s %% %s",(yyvsp[-3].str),(yyvsp[-3].str),(yyvsp[-1].expr).place); }
#line 2000 "y.tab.c"
    break;

  case 41: /* ASSIGN_STMT: IDENTIFIER BAND_ASN EXPR DOLLAR  */
#line 266 "parser.y"
                                       { emit("%s = %s & %s",(yyvsp[-3].str),(yyvsp[-3].str),(yyvsp[-1].expr).place); }
#line 2006 "y.tab.c"
    break;

  case 42: /* ASSIGN_STMT: IDENTIFIER BOR_ASN EXPR DOLLAR  */
#line 267 "parser.y"
                                       { emit("%s = %s | %s",(yyvsp[-3].str),(yyvsp[-3].str),(yyvsp[-1].expr).place); }
#line 2012 "y.tab.c"
    break;

  case 43: /* ASSIGN_STMT: IDENTIFIER INC DOLLAR  */
#line 268 "parser.y"
                            { emit("%s = %s + 1",(yyvsp[-2].str),(yyvsp[-2].str)); }
#line 2018 "y.tab.c"
    break;

  case 44: /* ASSIGN_STMT: IDENTIFIER DEC DOLLAR  */
#line 269 "parser.y"
                            { emit("%s = %s - 1",(yyvsp[-2].str),(yyvsp[-2].str)); }
#line 2024 "y.tab.c"
    break;

  case 45: /* SHOW_STMT: SHOW LPAREN EXPR RPAREN DOLLAR  */
#line 274 "parser.y"
                                       { emit("print %s",(yyvsp[-2].expr).place); }
#line 2030 "y.tab.c"
    break;

  case 46: /* SHOW_STMT: SHOW LPAREN STRING RPAREN DOLLAR  */
#line 275 "parser.y"
                                       { emit("print %s",(yyvsp[-2].str)); }
#line 2036 "y.tab.c"
    break;

  case 47: /* BOOLEXPR: EXPR LT EXPR  */
#line 280 "parser.y"
                    { BPList t=bp_make(code); emit("ifFalse %s < %s goto ",(yyvsp[-2].expr).place,(yyvsp[0].expr).place);
                      (yyval.bval).ts=t.start;(yyval.bval).tl=t.len; (yyval.bval).fs=t.start;(yyval.bval).fl=t.len; }
#line 2043 "y.tab.c"
    break;

  case 48: /* BOOLEXPR: EXPR GT EXPR  */
#line 282 "parser.y"
                    { BPList t=bp_make(code); emit("ifFalse %s > %s goto ",(yyvsp[-2].expr).place,(yyvsp[0].expr).place);
                      (yyval.bval).ts=t.start;(yyval.bval).tl=t.len; (yyval.bval).fs=t.start;(yyval.bval).fl=t.len; }
#line 2050 "y.tab.c"
    break;

  case 49: /* BOOLEXPR: EXPR LE EXPR  */
#line 284 "parser.y"
                    { BPList t=bp_make(code); emit("ifFalse %s <= %s goto ",(yyvsp[-2].expr).place,(yyvsp[0].expr).place);
                      (yyval.bval).ts=t.start;(yyval.bval).tl=t.len; (yyval.bval).fs=t.start;(yyval.bval).fl=t.len; }
#line 2057 "y.tab.c"
    break;

  case 50: /* BOOLEXPR: EXPR GE EXPR  */
#line 286 "parser.y"
                    { BPList t=bp_make(code); emit("ifFalse %s >= %s goto ",(yyvsp[-2].expr).place,(yyvsp[0].expr).place);
                      (yyval.bval).ts=t.start;(yyval.bval).tl=t.len; (yyval.bval).fs=t.start;(yyval.bval).fl=t.len; }
#line 2064 "y.tab.c"
    break;

  case 51: /* BOOLEXPR: EXPR EQ EXPR  */
#line 288 "parser.y"
                    { BPList t=bp_make(code); emit("ifFalse %s == %s goto ",(yyvsp[-2].expr).place,(yyvsp[0].expr).place);
                      (yyval.bval).ts=t.start;(yyval.bval).tl=t.len; (yyval.bval).fs=t.start;(yyval.bval).fl=t.len; }
#line 2071 "y.tab.c"
    break;

  case 52: /* BOOLEXPR: EXPR NE EXPR  */
#line 290 "parser.y"
                    { BPList t=bp_make(code); emit("ifFalse %s != %s goto ",(yyvsp[-2].expr).place,(yyvsp[0].expr).place);
                      (yyval.bval).ts=t.start;(yyval.bval).tl=t.len; (yyval.bval).fs=t.start;(yyval.bval).fl=t.len; }
#line 2078 "y.tab.c"
    break;

  case 53: /* BOOLEXPR: BOOLEXPR AND MARKER BOOLEXPR  */
#line 293 "parser.y"
        { BPList tl,fl1,fl2,tm;
          tl.start=(yyvsp[0].bval).ts; tl.len=(yyvsp[0].bval).tl;
          fl1.start=(yyvsp[-3].bval).fs; fl1.len=(yyvsp[-3].bval).fl;
          fl2.start=(yyvsp[0].bval).fs; fl2.len=(yyvsp[0].bval).fl;
          tm.start=(yyvsp[-3].bval).ts; tm.len=(yyvsp[-3].bval).tl;
          bp_patch(tm,(yyvsp[-1].ival));
          (yyval.bval).ts=tl.start;(yyval.bval).tl=tl.len;
          { BPList m=bp_merge(fl1,fl2); (yyval.bval).fs=m.start;(yyval.bval).fl=m.len; } }
#line 2091 "y.tab.c"
    break;

  case 54: /* BOOLEXPR: BOOLEXPR OR MARKER BOOLEXPR  */
#line 302 "parser.y"
        { BPList fl,tl1,tl2,fm;
          fl.start=(yyvsp[0].bval).fs; fl.len=(yyvsp[0].bval).fl;
          tl1.start=(yyvsp[-3].bval).ts; tl1.len=(yyvsp[-3].bval).tl;
          tl2.start=(yyvsp[0].bval).ts; tl2.len=(yyvsp[0].bval).tl;
          fm.start=(yyvsp[-3].bval).fs; fm.len=(yyvsp[-3].bval).fl;
          bp_patch(fm,(yyvsp[-1].ival));
          (yyval.bval).fs=fl.start;(yyval.bval).fl=fl.len;
          { BPList m=bp_merge(tl1,tl2); (yyval.bval).ts=m.start;(yyval.bval).tl=m.len; } }
#line 2104 "y.tab.c"
    break;

  case 55: /* BOOLEXPR: NOT BOOLEXPR  */
#line 311 "parser.y"
        { (yyval.bval).ts=(yyvsp[0].bval).fs;(yyval.bval).tl=(yyvsp[0].bval).fl; (yyval.bval).fs=(yyvsp[0].bval).ts;(yyval.bval).fl=(yyvsp[0].bval).tl; }
#line 2110 "y.tab.c"
    break;

  case 56: /* BOOLEXPR: LPAREN BOOLEXPR RPAREN  */
#line 312 "parser.y"
                             { (yyval.bval)=(yyvsp[-1].bval); }
#line 2116 "y.tab.c"
    break;

  case 57: /* MARKER: %empty  */
#line 315 "parser.y"
         { BPList m=bp_make(code); (yyval.ival)=code; emit("goto "); (void)m; }
#line 2122 "y.tab.c"
    break;

  case 58: /* IF_OPEN: WHEN LPAREN BOOLEXPR RPAREN BEGIN_TOK  */
#line 320 "parser.y"
        { int tl=new_label();
          { BPList t; t.start=(yyvsp[-2].bval).ts; t.len=(yyvsp[-2].bval).tl; bp_patch(t,tl); }
          emit("L%d:",tl);
          (yyval.bval).ts=(yyvsp[-2].bval).ts; (yyval.bval).tl=(yyvsp[-2].bval).tl; (yyval.bval).fs=(yyvsp[-2].bval).fs; (yyval.bval).fl=(yyvsp[-2].bval).fl; }
#line 2131 "y.tab.c"
    break;

  case 59: /* IF_STMT: IF_OPEN STMTLIST END_TOK  */
#line 328 "parser.y"
        { int end=new_label(), fl=new_label();
          emit("goto L%d",end);
          { BPList f; f.start=(yyvsp[-2].bval).fs; f.len=(yyvsp[-2].bval).fl; bp_patch(f,fl); }
          emit("L%d:",fl);
          emit("L%d:",end); }
#line 2141 "y.tab.c"
    break;

  case 60: /* $@1: %empty  */
#line 334 "parser.y"
        { int el=new_label(), fl=new_label();
          emit("goto L%d_end",el);
          { BPList f; f.start=(yyvsp[-4].bval).fs; f.len=(yyvsp[-4].bval).fl; bp_patch(f,fl); }
          emit("L%d:",fl); }
#line 2150 "y.tab.c"
    break;

  case 61: /* IF_STMT: IF_OPEN STMTLIST END_TOK OTHERWISE BEGIN_TOK $@1 STMTLIST END_TOK  */
#line 339 "parser.y"
        { int end=new_label(); emit("L%d_end:",end); }
#line 2156 "y.tab.c"
    break;

  case 62: /* $@2: %empty  */
#line 345 "parser.y"
        { int cl=new_label(); push_cnt(cl); emit("L%d:",cl); }
#line 2162 "y.tab.c"
    break;

  case 63: /* $@3: %empty  */
#line 347 "parser.y"
        { int tl=new_label(); push_brk(new_label());
          { BPList t; t.start=(yyvsp[-2].bval).ts; t.len=(yyvsp[-2].bval).tl; bp_patch(t,tl); }
          emit("L%d:",tl); }
#line 2170 "y.tab.c"
    break;

  case 64: /* LOOP_STMT: LOOP LPAREN $@2 BOOLEXPR RPAREN BEGIN_TOK $@3 STMTLIST END_TOK  */
#line 351 "parser.y"
        { int cl2=pop_cnt(), bl=pop_brk(), fl=new_label();
          emit("goto L%d",cl2);
          { BPList f; f.start=(yyvsp[-5].bval).fs; f.len=(yyvsp[-5].bval).fl; bp_patch(f,fl); }
          emit("L%d:",fl);
          if(bl>=0) emit("L%d:",bl); }
#line 2180 "y.tab.c"
    break;

  case 65: /* $@4: %empty  */
#line 361 "parser.y"
        { int sl=new_label(); push_cnt(sl); push_brk(new_label()); emit("L%d:",sl); }
#line 2186 "y.tab.c"
    break;

  case 66: /* DOWHILE_STMT: REPEAT $@4 BEGIN_TOK STMTLIST END_TOK LOOP LPAREN BOOLEXPR RPAREN DOLLAR  */
#line 364 "parser.y"
        { int cl=pop_cnt(), bl=pop_brk(), fl=new_label();
          { BPList t; t.start=(yyvsp[-2].bval).ts; t.len=(yyvsp[-2].bval).tl; bp_patch(t,cl); }
          { BPList f; f.start=(yyvsp[-2].bval).fs; f.len=(yyvsp[-2].bval).fl; bp_patch(f,fl); }
          emit("L%d:",fl);
          if(bl>=0) emit("L%d:",bl); }
#line 2196 "y.tab.c"
    break;

  case 67: /* $@5: %empty  */
#line 378 "parser.y"
        { int cl=new_label(), tl=new_label();
          push_cnt(cl); push_brk(new_label());
          emit("%s = %s",(yyvsp[-7].str),(yyvsp[-5].expr).place);
          emit("L%d_for:",cl);
          { BPList t; t.start=(yyvsp[-3].bval).ts; t.len=(yyvsp[-3].bval).tl; bp_patch(t,tl); }
          emit("L%d:",tl); }
#line 2207 "y.tab.c"
    break;

  case 68: /* FOR_STMT: ITERATE LPAREN IDENTIFIER IS EXPR DOLLAR BOOLEXPR DOLLAR FOR_STEP RPAREN $@5 BEGIN_TOK STMTLIST END_TOK  */
#line 385 "parser.y"
        { int cl2=pop_cnt(), bl=pop_brk(), fl=new_label();
          emit("%s = %s",for_lhs,for_rhs);
          emit("goto L%d_for",cl2);
          { BPList f; f.start=(yyvsp[-7].bval).fs; f.len=(yyvsp[-7].bval).fl; bp_patch(f,fl); }
          emit("L%d:",fl);
          if(bl>=0) emit("L%d:",bl); }
#line 2218 "y.tab.c"
    break;

  case 69: /* FOR_STEP: IDENTIFIER IS EXPR  */
#line 395 "parser.y"
      { strncpy(for_lhs,(yyvsp[-2].str),63); strncpy(for_rhs,(yyvsp[0].expr).place,MAX_LINE-1); strcpy((yyval.str),""); }
#line 2224 "y.tab.c"
    break;

  case 70: /* $@6: %empty  */
#line 401 "parser.y"
        { push_brk(new_label()); emit("switch_on %s",(yyvsp[-2].expr).place); }
#line 2230 "y.tab.c"
    break;

  case 71: /* SWITCH_STMT: SWITCH LPAREN EXPR RPAREN BEGIN_TOK $@6 CASELIST END_TOK  */
#line 403 "parser.y"
        { int bl=pop_brk(); if(bl>=0) emit("L%d:",bl); }
#line 2236 "y.tab.c"
    break;

  case 74: /* $@7: %empty  */
#line 408 "parser.y"
                               { emit("case %s:",(yyvsp[-1].str)); }
#line 2242 "y.tab.c"
    break;

  case 76: /* $@8: %empty  */
#line 409 "parser.y"
                               { emit("default:"); }
#line 2248 "y.tab.c"
    break;

  case 78: /* BREAK_STMT: BREAK_TOK DOLLAR  */
#line 415 "parser.y"
      { int bl=brtop>0?brk[brtop-1]:-1;
        if(bl<0) fprintf(stderr,"Err: exit outside loop line %d\n",yylineno);
        else emit("goto L%d",bl); }
#line 2256 "y.tab.c"
    break;

  case 79: /* CONTINUE_STMT: CONTINUE_TOK DOLLAR  */
#line 421 "parser.y"
      { int cl=cntop>0?cnt[cntop-1]:-1;
        if(cl<0) fprintf(stderr,"Err: skip outside loop line %d\n",yylineno);
        else emit("goto L%d",cl); }
#line 2264 "y.tab.c"
    break;

  case 80: /* $@9: %empty  */
#line 429 "parser.y"
        { strncpy(cur_func,(yyvsp[0].str),63); func_add((yyvsp[0].str),(yyvsp[-1].str)); push_scope(); emit("BeginFunc %s",(yyvsp[0].str)); }
#line 2270 "y.tab.c"
    break;

  case 81: /* FUNC_DECL: FUNC DTYPE IDENTIFIER $@9 LPAREN PLIST RPAREN BEGIN_TOK STMTLIST END_TOK  */
#line 432 "parser.y"
        { emit("EndFunc %s",cur_func); pop_scope(); cur_func[0]=0; }
#line 2276 "y.tab.c"
    break;

  case 85: /* PARAM: DTYPE IDENTIFIER  */
#line 439 "parser.y"
      { Func *f=func_get(cur_func);
        sym_put((yyvsp[0].str),(yyvsp[-1].str),0,0,0);
        if(f) func_param(f,(yyvsp[0].str),(yyvsp[-1].str));
        emit("PopParam %s",(yyvsp[0].str)); }
#line 2285 "y.tab.c"
    break;

  case 86: /* RET_STMT: RET EXPR DOLLAR  */
#line 447 "parser.y"
                       { emit("return %s",(yyvsp[-1].expr).place); }
#line 2291 "y.tab.c"
    break;

  case 87: /* RET_STMT: RET DOLLAR  */
#line 448 "parser.y"
                       { emit("return"); }
#line 2297 "y.tab.c"
    break;

  case 88: /* $@10: %empty  */
#line 453 "parser.y"
                             { cur_argc=0; }
#line 2303 "y.tab.c"
    break;

  case 89: /* CALL_STMT: CALL IDENTIFIER LPAREN $@10 ARGLIST RPAREN DOLLAR  */
#line 454 "parser.y"
      { Func *f=func_get((yyvsp[-5].str));
        if(!f){fprintf(stderr,"Err: func '%s' undeclared line %d\n",(yyvsp[-5].str),yylineno);error_flag=1;}
        else if(f->nparams!=cur_argc)
            fprintf(stderr,"Warn: '%s' expects %d args got %d line %d\n",(yyvsp[-5].str),f->nparams,cur_argc,yylineno);
        emit("call %s",(yyvsp[-5].str)); }
#line 2313 "y.tab.c"
    break;

  case 90: /* ARGLIST: ARGLIST COMMA EXPR  */
#line 462 "parser.y"
                         { emit("PushParam %s",(yyvsp[0].expr).place); cur_argc++; }
#line 2319 "y.tab.c"
    break;

  case 91: /* ARGLIST: EXPR  */
#line 463 "parser.y"
                         { emit("PushParam %s",(yyvsp[0].expr).place); cur_argc++; }
#line 2325 "y.tab.c"
    break;

  case 93: /* EXPR: EXPR PLUS TERM  */
#line 470 "parser.y"
      { char fo[64];
        if(fold((yyvsp[-2].expr).place,'+',(yyvsp[0].expr).place,fo)){ strcpy((yyval.expr).place,fo); }
        else { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); emit("t%d = %s + %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
        strcpy((yyval.expr).type,wider((yyvsp[-2].expr).type,(yyvsp[0].expr).type)); }
#line 2334 "y.tab.c"
    break;

  case 94: /* EXPR: EXPR MINUS TERM  */
#line 475 "parser.y"
      { char fo[64];
        if(fold((yyvsp[-2].expr).place,'-',(yyvsp[0].expr).place,fo)){ strcpy((yyval.expr).place,fo); }
        else { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); emit("t%d = %s - %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
        strcpy((yyval.expr).type,wider((yyvsp[-2].expr).type,(yyvsp[0].expr).type)); }
#line 2343 "y.tab.c"
    break;

  case 95: /* EXPR: EXPR AND EXPR  */
#line 480 "parser.y"
      { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,"bool");
        emit("t%d = %s && %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
#line 2350 "y.tab.c"
    break;

  case 96: /* EXPR: EXPR OR EXPR  */
#line 483 "parser.y"
      { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,"bool");
        emit("t%d = %s || %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
#line 2357 "y.tab.c"
    break;

  case 97: /* EXPR: EXPR LT EXPR  */
#line 486 "parser.y"
      { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,"bool");
        emit("t%d = %s < %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
#line 2364 "y.tab.c"
    break;

  case 98: /* EXPR: EXPR GT EXPR  */
#line 489 "parser.y"
      { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,"bool");
        emit("t%d = %s > %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
#line 2371 "y.tab.c"
    break;

  case 99: /* EXPR: EXPR LE EXPR  */
#line 492 "parser.y"
      { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,"bool");
        emit("t%d = %s <= %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
#line 2378 "y.tab.c"
    break;

  case 100: /* EXPR: EXPR GE EXPR  */
#line 495 "parser.y"
      { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,"bool");
        emit("t%d = %s >= %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
#line 2385 "y.tab.c"
    break;

  case 101: /* EXPR: EXPR EQ EXPR  */
#line 498 "parser.y"
      { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,"bool");
        emit("t%d = %s == %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
#line 2392 "y.tab.c"
    break;

  case 102: /* EXPR: EXPR NE EXPR  */
#line 501 "parser.y"
      { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,"bool");
        emit("t%d = %s != %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
#line 2399 "y.tab.c"
    break;

  case 103: /* EXPR: TERM  */
#line 503 "parser.y"
           { (yyval.expr)=(yyvsp[0].expr); }
#line 2405 "y.tab.c"
    break;

  case 104: /* TERM: TERM MULT FACTOR  */
#line 508 "parser.y"
      { char fo[64];
        if(fold((yyvsp[-2].expr).place,'*',(yyvsp[0].expr).place,fo)){ strcpy((yyval.expr).place,fo); }
        else { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); emit("t%d = %s * %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
        strcpy((yyval.expr).type,wider((yyvsp[-2].expr).type,(yyvsp[0].expr).type)); }
#line 2414 "y.tab.c"
    break;

  case 105: /* TERM: TERM DIV FACTOR  */
#line 513 "parser.y"
      { char fo[64];
        if(fold((yyvsp[-2].expr).place,'/',(yyvsp[0].expr).place,fo)){ strcpy((yyval.expr).place,fo); }
        else { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); emit("t%d = %s / %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
        strcpy((yyval.expr).type,wider((yyvsp[-2].expr).type,(yyvsp[0].expr).type)); }
#line 2423 "y.tab.c"
    break;

  case 106: /* TERM: TERM MOD FACTOR  */
#line 518 "parser.y"
      { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,"int");
        emit("t%d = %s %% %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
#line 2430 "y.tab.c"
    break;

  case 107: /* TERM: TERM LSHIFT FACTOR  */
#line 521 "parser.y"
      { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,(yyvsp[-2].expr).type);
        emit("t%d = %s << %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
#line 2437 "y.tab.c"
    break;

  case 108: /* TERM: TERM RSHIFT FACTOR  */
#line 524 "parser.y"
      { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,(yyvsp[-2].expr).type);
        emit("t%d = %s >> %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
#line 2444 "y.tab.c"
    break;

  case 109: /* TERM: TERM BAND FACTOR  */
#line 527 "parser.y"
      { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,(yyvsp[-2].expr).type);
        emit("t%d = %s & %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
#line 2451 "y.tab.c"
    break;

  case 110: /* TERM: TERM BOR FACTOR  */
#line 530 "parser.y"
      { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,(yyvsp[-2].expr).type);
        emit("t%d = %s | %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
#line 2458 "y.tab.c"
    break;

  case 111: /* TERM: TERM BXOR FACTOR  */
#line 533 "parser.y"
      { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,(yyvsp[-2].expr).type);
        emit("t%d = %s ^ %s",t,(yyvsp[-2].expr).place,(yyvsp[0].expr).place); }
#line 2465 "y.tab.c"
    break;

  case 112: /* TERM: FACTOR  */
#line 535 "parser.y"
             { (yyval.expr)=(yyvsp[0].expr); }
#line 2471 "y.tab.c"
    break;

  case 113: /* FACTOR: NUMBER  */
#line 540 "parser.y"
      { strcpy((yyval.expr).place,(yyvsp[0].str)); strcpy((yyval.expr).type,strchr((yyvsp[0].str),'.')?"float":"int"); }
#line 2477 "y.tab.c"
    break;

  case 114: /* FACTOR: CHARLIT  */
#line 542 "parser.y"
      { strcpy((yyval.expr).place,(yyvsp[0].str)); strcpy((yyval.expr).type,"char"); }
#line 2483 "y.tab.c"
    break;

  case 115: /* FACTOR: IDENTIFIER  */
#line 544 "parser.y"
      { Entry *e=sym_get((yyvsp[0].str));
        if(!e){fprintf(stderr,"Err: '%s' undeclared line %d\n",(yyvsp[0].str),yylineno);error_flag=1;strcpy((yyval.expr).type,"int");}
        else strcpy((yyval.expr).type,e->type);
        strcpy((yyval.expr).place,(yyvsp[0].str)); }
#line 2492 "y.tab.c"
    break;

  case 116: /* FACTOR: IDENTIFIER LBRACKET EXPR RBRACKET  */
#line 549 "parser.y"
      { Entry *e=sym_get((yyvsp[-3].str));
        if(!e){fprintf(stderr,"Err: '%s' undeclared line %d\n",(yyvsp[-3].str),yylineno);error_flag=1;strcpy((yyval.expr).type,"int");}
        else strcpy((yyval.expr).type,e->type);
        { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); emit("t%d = %s[%s]",t,(yyvsp[-3].str),(yyvsp[-1].expr).place); } }
#line 2501 "y.tab.c"
    break;

  case 117: /* FACTOR: MINUS FACTOR  */
#line 554 "parser.y"
      { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,(yyvsp[0].expr).type);
        emit("t%d = -%s",t,(yyvsp[0].expr).place); }
#line 2508 "y.tab.c"
    break;

  case 118: /* FACTOR: BNOT FACTOR  */
#line 557 "parser.y"
      { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,(yyvsp[0].expr).type);
        emit("t%d = ~%s",t,(yyvsp[0].expr).place); }
#line 2515 "y.tab.c"
    break;

  case 119: /* FACTOR: NOT FACTOR  */
#line 560 "parser.y"
      { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,"bool");
        emit("t%d = !%s",t,(yyvsp[0].expr).place); }
#line 2522 "y.tab.c"
    break;

  case 120: /* FACTOR: LPAREN EXPR RPAREN  */
#line 562 "parser.y"
                         { (yyval.expr)=(yyvsp[-1].expr); }
#line 2528 "y.tab.c"
    break;

  case 121: /* FACTOR: SIZEOF LPAREN IDENTIFIER RPAREN  */
#line 564 "parser.y"
      { Entry *e=sym_get((yyvsp[-1].str)); int sz=4;
        if(e){ if(!strcmp(e->type,"char"))sz=1; else if(!strcmp(e->type,"short"))sz=2;
               else if(!strcmp(e->type,"double")||!strcmp(e->type,"long"))sz=8;
               if(e->is_array) sz*=e->array_size; }
        { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); strcpy((yyval.expr).type,"int"); emit("t%d = %d",t,sz); } }
#line 2538 "y.tab.c"
    break;

  case 122: /* $@11: %empty  */
#line 569 "parser.y"
                             { cur_argc=0; }
#line 2544 "y.tab.c"
    break;

  case 123: /* FACTOR: CALL IDENTIFIER LPAREN $@11 ARGLIST RPAREN  */
#line 570 "parser.y"
      { Func *f=func_get((yyvsp[-4].str));
        if(!f){fprintf(stderr,"Err: func '%s' undeclared line %d\n",(yyvsp[-4].str),yylineno);error_flag=1;strcpy((yyval.expr).type,"int");}
        else strcpy((yyval.expr).type,f->ret);
        { int t=new_temp(); sprintf((yyval.expr).place,"t%d",t); emit("t%d = call %s",t,(yyvsp[-4].str)); } }
#line 2553 "y.tab.c"
    break;


#line 2557 "y.tab.c"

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
      yyerror (YY_("syntax error"));
    }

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
                      yytoken, &yylval);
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


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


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
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 576 "parser.y"


void yyerror(const char *s){ fprintf(stderr,"Syntax error line %d: %s\n",yylineno,s); error_flag=1; }

/* ── Optimizations ── */
static void opt_fold(void){
    int i; char l[64],a[64],op[4],b[64],r[64];
    for(i=0;i<code;i++)
        if(sscanf(imcode[i],"%63s = %63s %1s %63s",l,a,op,b)==4 && strlen(op)==1 && fold(a,op[0],b,r))
            snprintf(imcode[i],MAX_LINE-1,"%s = %s",l,r);
}
static void opt_alg(void){
    int i; char l[64],a[64],op[4],b[64];
    for(i=0;i<code;i++){
        if(sscanf(imcode[i],"%63s = %63s %3s %63s",l,a,op,b)!=4) continue;
        if((!strcmp(op,"*")&&!strcmp(b,"1"))||(!strcmp(op,"*")&&!strcmp(a,"1")))
            { snprintf(imcode[i],MAX_LINE-1,"%s = %s",l,!strcmp(b,"1")?a:b); continue; }
        if(!strcmp(op,"*")&&(!strcmp(b,"0")||!strcmp(a,"0")))
            { snprintf(imcode[i],MAX_LINE-1,"%s = 0",l); continue; }
        if((!strcmp(op,"+")&&!strcmp(b,"0"))||(!strcmp(op,"-")&&!strcmp(b,"0")))
            { snprintf(imcode[i],MAX_LINE-1,"%s = %s",l,a); continue; }
        if(!strcmp(op,"+")&&!strcmp(a,"0")){ snprintf(imcode[i],MAX_LINE-1,"%s = %s",l,b); continue; }
        if(!strcmp(op,"-")&&!strcmp(a,b))  { snprintf(imcode[i],MAX_LINE-1,"%s = 0",l);   continue; }
        if(!strcmp(op,"^")&&!strcmp(a,b))  { snprintf(imcode[i],MAX_LINE-1,"%s = 0",l);   continue; }
        if(!strcmp(op,"/")&&!strcmp(b,"1")){ snprintf(imcode[i],MAX_LINE-1,"%s = %s",l,a); continue; }
    }
}
static void opt_strength(void){
    int i; char l[64],a[64],op[4],b[64];
    for(i=0;i<code;i++){
        long bv; int sh=0; long v;
        if(sscanf(imcode[i],"%63s = %63s %3s %63s",l,a,op,b)!=4) continue;
        if(!is_num(b)) continue;
        bv=atol(b); v=bv;
        if(v>1){ int p=0; while(v>1){if(v&1){p=-1;break;}v>>=1;p++;} if(p>0)sh=p; }
        if(sh>0){
            if(!strcmp(op,"*")){ snprintf(imcode[i],MAX_LINE-1,"%s = %s << %d",l,a,sh); }
            if(!strcmp(op,"/")){ snprintf(imcode[i],MAX_LINE-1,"%s = %s >> %d",l,a,sh); }
        }
    }
}
static void opt_deadstore(void){
    int i; char l1[64],l2[64],d[MAX_LINE],tmp[MAX_LINE];
    for(i=0;i<code-1;i++){
        if(sscanf(imcode[i],  "%63s = %255[^\n]",l1,d)!=2) continue;
        if(sscanf(imcode[i+1],"%63s = %255[^\n]",l2,d)!=2) continue;
        if(!strcmp(l1,l2)&&l1[0]=='t'){
            strncpy(tmp,imcode[i],MAX_LINE-1); tmp[MAX_LINE-1]=0;
            snprintf(imcode[i],MAX_LINE-1,"// dead: %s",tmp);
        }
    }
}
static void opt_identity(void){
    int i; char l[64],r[64],tmp[MAX_LINE];
    for(i=0;i<code;i++){
        if(sscanf(imcode[i],"%63s = %63s",l,r)==2 && !strcmp(l,r)){
            strncpy(tmp,imcode[i],MAX_LINE-1); tmp[MAX_LINE-1]=0;
            snprintf(imcode[i],MAX_LINE-1,"// id: %s",tmp);
        }
    }
}
static void opt_dupload(void){
    int i; char tmp[MAX_LINE];
    for(i=1;i<code;i++){
        if(!strcmp(imcode[i],imcode[i-1])&&imcode[i][0]!='/'){
            strncpy(tmp,imcode[i],MAX_LINE-1); tmp[MAX_LINE-1]=0;
            snprintf(imcode[i],MAX_LINE-1,"// dup: %s",tmp);
        }
    }
}
static void opt_peep(void){
    int i; char l1[64],r1[64],l2[64],r2[64],tmp[MAX_LINE];
    for(i=0;i<code-1;i++){
        if(sscanf(imcode[i],  "%63s = %63s",l1,r1)!=2) continue;
        if(sscanf(imcode[i+1],"%63s = %63s",l2,r2)!=2) continue;
        if(!strcmp(l2,r1)&&!strcmp(r2,l1)){
            strncpy(tmp,imcode[i+1],MAX_LINE-1); tmp[MAX_LINE-1]=0;
            snprintf(imcode[i+1],MAX_LINE-1,"// peep: %s",tmp);
        }
    }
}
void run_opts(void){
    int p; for(p=0;p<6;p++){ opt_fold();opt_alg();opt_strength();opt_deadstore();opt_identity();opt_dupload();opt_peep(); }
}

/* ── DOT writers ── */
static void dot_sym(const char *path){
    FILE *f=fopen(path,"w"); Env *e; if(!f)return;
    fprintf(f,"digraph S{\ngraph[bgcolor=\"#0f172a\"];\n"
              "node[shape=record,style=filled,fillcolor=\"#1e293b\","
              "fontcolor=\"#e2e8f0\",color=\"#38bdf8\",fontname=\"Courier\"];\n"
              "edge[color=\"#38bdf8\"];\n"
              "root[label=\"{Scope}\",fillcolor=\"#0369a1\"];\n");
    for(e=cur_env;e;e=e->parent){ int b; Entry *p;
        for(b=0;b<TABLE_SIZE;b++) for(p=e->table[b];p;p=p->next){
            char s[80]; int i=0; const char *c;
            for(c=p->name;*c&&i<78;c++) s[i++]=(isalnum((unsigned char)*c)||*c=='_')?*c:'_';
            s[i]=0;
            fprintf(f,"  %s_%d[label=\"{%s|%s%s%s}\"];\n  root->%s_%d;\n",
                    s,p->scope,p->name,p->is_func?p->ret_type:p->type,
                    p->is_array?" []":"",p->is_const?" const":"",s,p->scope);
        }
    }
    { Func *fn; for(fn=func_list;fn;fn=fn->next){
        fprintf(f,"  fn_%s[label=\"{func %s|ret:%s|p:%d}\",fillcolor=\"#7c3aed\"];\n  root->fn_%s;\n",
                fn->name,fn->name,fn->ret,fn->nparams,fn->name); }
    }
    fprintf(f,"}\n"); fclose(f);
}
static void dot_cfg(const char *path){
    FILE *f=fopen(path,"w"); int i,bi,bj,nl=0,leaders[MAX_CODE]; if(!f)return;
    fprintf(f,"digraph CFG{\ngraph[bgcolor=\"#0f172a\"];\n"
              "node[shape=box,style=filled,fillcolor=\"#1e293b\","
              "fontcolor=\"#e2e8f0\",color=\"#34d399\",fontname=\"Courier\"];\n"
              "edge[color=\"#34d399\"];\n");
    leaders[nl++]=0;
    for(i=0;i<code;i++){
        if(strncmp(imcode[i],"goto",4)==0||strncmp(imcode[i],"ifFalse",7)==0||
           strncmp(imcode[i],"return",6)==0){ if(i+1<code) leaders[nl++]=i+1; }
        if(imcode[i][0]=='L'&&strchr(imcode[i],':')) leaders[nl++]=i;
    }
    for(i=0;i<nl;i++) for(bj=i+1;bj<nl;bj++) if(leaders[bj]<leaders[i]){int t=leaders[i];leaders[i]=leaders[bj];leaders[bj]=t;}
    { int u=0; for(i=0;i<nl;i++) if(i==0||leaders[i]!=leaders[i-1]) leaders[u++]=leaders[i]; nl=u; }
    for(bi=0;bi<nl;bi++){
        int s=leaders[bi],e=(bi+1<nl)?leaders[bi+1]:code;
        fprintf(f,"  B%d[label=\"B%d\\n",bi,bi);
        for(i=s;i<e&&i<s+4;i++){
            char *c; for(c=imcode[i];*c;c++){
                if(*c=='"'||*c=='\\'||*c=='<'||*c=='>'||*c=='{'||*c=='}') fputc('\\',f); fputc(*c,f); }
            fputc('\\',f); fputc('n',f);
        }
        if(e-s>4) fprintf(f,"...");
        fprintf(f,"\"];\n");
        if(bi+1<nl){
            char *last=imcode[e>0?e-1:0];
            if(strncmp(last,"goto",4)==0){ char lb[50];
                if(sscanf(last,"goto %49s",lb)==1) for(bj=0;bj<nl;bj++) if(strncmp(imcode[leaders[bj]],lb,strlen(lb))==0) fprintf(f,"  B%d->B%d;\n",bi,bj);
            } else if(strncmp(last,"ifFalse",7)==0){ char lb[50],*g;
                fprintf(f,"  B%d->B%d[label=\"T\"];\n",bi,bi+1);
                g=strstr(last,"goto "); if(g&&sscanf(g,"goto %49s",lb)==1) for(bj=0;bj<nl;bj++) if(strncmp(imcode[leaders[bj]],lb,strlen(lb))==0) fprintf(f,"  B%d->B%d[label=\"F\"];\n",bi,bj);
            } else if(strncmp(last,"return",6)!=0) fprintf(f,"  B%d->B%d;\n",bi,bi+1);
        }
    }
    fprintf(f,"}\n"); fclose(f);
}
static void dot_call(const char *path){
    FILE *f=fopen(path,"w"); Func *fn; int i; char cur[64]; if(!f)return;
    strcpy(cur,"__main__");
    fprintf(f,"digraph CG{\ngraph[bgcolor=\"#0f172a\"];\n"
              "node[shape=ellipse,style=filled,fillcolor=\"#7c3aed\","
              "fontcolor=\"white\",color=\"#a78bfa\",fontname=\"Courier\"];\n"
              "edge[color=\"#a78bfa\"];\n"
              "__main__[label=\"main\",fillcolor=\"#0369a1\"];\n");
    for(fn=func_list;fn;fn=fn->next)
        fprintf(f,"  %s[label=\"%s\\nret:%s\\np:%d\"];\n",fn->name,fn->name,fn->ret,fn->nparams);
    for(i=0;i<code;i++){
        char ce[64];
        if(strncmp(imcode[i],"BeginFunc ",10)==0) sscanf(imcode[i],"BeginFunc %63s",cur);
        else if(sscanf(imcode[i],"call %63s",ce)==1||sscanf(imcode[i],"%*s = call %63s",ce)==1)
            fprintf(f,"  %s->%s;\n",cur,ce);
    }
    fprintf(f,"}\n"); fclose(f);
}

/* ── HTML dashboard ── */
static void write_html(const char *od){
    char p[256]; FILE *h; Env *e; Func *fn; int i;
    int vc=0,fc=0,ac=0,tc=0;
    for(e=cur_env;e;e=e->parent){ int b; Entry *ep; for(b=0;b<TABLE_SIZE;b++) for(ep=e->table[b];ep;ep=ep->next){vc++;if(ep->is_array)ac++;} }
    for(fn=func_list;fn;fn=fn->next) fc++;
    for(i=0;i<code;i++) if(strncmp(imcode[i],"// ",3)!=0) tc++;

    snprintf(p,255,"%s/styles.css",od); h=fopen(p,"w");
    fprintf(h,":root{--bg:#0f172a;--card:#1e293b;--ac:#38bdf8;--g:#34d399;--pu:#a78bfa;--tx:#e2e8f0;--mu:#94a3b8}"
              "*{box-sizing:border-box;margin:0;padding:0}"
              "body{font-family:'Segoe UI',system-ui,sans-serif;background:var(--bg);color:var(--tx);min-height:100vh}"
              "nav{background:#0d1526;border-bottom:1px solid #1e3a5f;padding:0 2rem;display:flex;align-items:center;position:sticky;top:0;z-index:100}"
              "nav .brand{font-size:1.2rem;font-weight:700;color:var(--ac);padding:1rem 1.5rem 1rem 0;border-right:1px solid #1e3a5f;margin-right:1rem}"
              "nav a{color:var(--mu);text-decoration:none;padding:.8rem 1rem;border-bottom:3px solid transparent;font-size:.9rem;transition:.2s}"
              "nav a:hover,nav a.active{color:var(--tx);border-bottom-color:var(--ac)}"
              ".page{display:none;padding:2rem;max-width:1400px;margin:0 auto}.page.active{display:block}"
              "h1{font-size:1.6rem;margin-bottom:1.5rem;color:var(--ac)}"
              "h2{font-size:1.1rem;color:var(--g);margin-bottom:1rem}"
              ".card{background:var(--card);border-radius:12px;padding:1.5rem;border:1px solid #1e3a5f;margin-bottom:1.5rem}"
              ".sg{display:grid;grid-template-columns:repeat(auto-fit,minmax(150px,1fr));gap:1rem;margin-bottom:1.5rem}"
              ".st{background:var(--card);border-radius:10px;padding:1.2rem;border:1px solid #1e3a5f;text-align:center}"
              ".sv{font-size:2rem;font-weight:800;color:var(--ac)}.sl{font-size:.8rem;color:var(--mu);margin-top:.3rem}"
              "table{width:100%%;border-collapse:collapse;font-size:.88rem}"
              "th{background:#0d1526;color:var(--ac);padding:.6rem .8rem;text-align:left;border-bottom:1px solid #1e3a5f}"
              "td{padding:.5rem .8rem;border-bottom:1px solid #1a2744;color:var(--mu)}"
              "tr:hover td{background:#162032;color:var(--tx)}"
              ".tac{font-family:'Courier New',monospace;font-size:.82rem;background:#070f1e;border:1px solid #1e3a5f;border-radius:8px;padding:1rem;overflow-x:auto;line-height:1.7}"
              ".ln{color:#334155;user-select:none;margin-right:.8rem}"
              ".kw{color:#38bdf8}.lbl{color:#34d399;font-weight:700}.cmt{color:#475569;font-style:italic}.tmp{color:#a78bfa}"
              ".gi{max-width:100%%;border-radius:8px;border:1px solid #1e3a5f;background:#070f1e}"
              ".badge{display:inline-block;padding:.2em .7em;border-radius:999px;font-size:.75rem;font-weight:600}"
              ".bb{background:#1d4ed8;color:#bfdbfe}.bp{background:#4c1d95;color:#ddd6fe}");
    fclose(h);

    snprintf(p,255,"%s/index.html",od); h=fopen(p,"w");
    fprintf(h,"<!DOCTYPE html><html lang='en'><head><meta charset='UTF-8'>"
              "<meta name='viewport' content='width=device-width,initial-scale=1'>"
              "<title>Compiler Dashboard</title><link rel='stylesheet' href='styles.css'></head><body>\n"
              "<nav><span class='brand'>&#x2699; Compiler</span>"
              "<a href='#' class='active' onclick='show(\"home\",this)'>Overview</a>"
              "<a href='#' onclick='show(\"tac\",this)'>TAC</a>"
              "<a href='#' onclick='show(\"cfg\",this)'>CFG</a>"
              "<a href='#' onclick='show(\"sym\",this)'>Symbols</a>"
              "<a href='#' onclick='show(\"call\",this)'>Call Graph</a></nav>\n");

    /* Overview */
    fprintf(h,"<div id='home' class='page active'><h1>Compilation Overview</h1>"
              "<div class='sg'>"
              "<div class='st'><div class='sv'>%s</div><div class='sl'>Status</div></div>"
              "<div class='st'><div class='sv' style='color:#34d399'>%d</div><div class='sl'>TAC Lines</div></div>"
              "<div class='st'><div class='sv' style='color:#a78bfa'>%d</div><div class='sl'>Functions</div></div>"
              "<div class='st'><div class='sv' style='color:#fb923c'>%d</div><div class='sl'>Variables</div></div>"
              "<div class='st'><div class='sv' style='color:#f472b6'>%d</div><div class='sl'>Arrays</div></div>"
              "</div>"
              "<div class='card'><h2>Info</h2><p style='color:var(--mu);line-height:1.8'>"
              "Language: <b style='color:var(--tx)'>Custom dialect</b><br>"
              "Backend: <b style='color:var(--tx)'>TAC + 6-pass Optimizer</b><br>"
              "Symbol Table: <b style='color:var(--tx)'>Chained Hash-Map scope chains</b><br>"
              "Control Flow: <b style='color:var(--tx)'>Full Backpatching</b>"
              "</p></div></div>\n",
              error_flag?"&#x274C; Error":"&#x2705; OK",tc,fc,vc,ac);

    /* TAC */
    fprintf(h,"<div id='tac' class='page'><h1>Three-Address Code</h1><div class='card'><div class='tac'>\n");
    for(i=0;i<code;i++){
        const char *cl=""; char *ln=imcode[i];
        if(strncmp(ln,"// ",3)==0) cl="cmt";
        else if(ln[0]=='L'&&strchr(ln,':')) cl="lbl";
        else if(strncmp(ln,"Begin",5)==0||strncmp(ln,"End",3)==0||
                strncmp(ln,"goto",4)==0||strncmp(ln,"return",6)==0) cl="kw";
        else if(ln[0]=='t'&&isdigit((unsigned char)ln[1])) cl="tmp";
        fprintf(h,"<span class='ln'>%4d</span><span class='%s'>",i,cl);
        { char *c; for(c=ln;*c;c++){ if(*c=='<')fprintf(h,"&lt;"); else if(*c=='>')fprintf(h,"&gt;"); else if(*c=='&')fprintf(h,"&amp;"); else fputc(*c,h); } }
        fprintf(h,"</span><br>\n");
    }
    fprintf(h,"</div></div></div>\n");

    /* CFG */
    fprintf(h,"<div id='cfg' class='page'><h1>Control Flow Graph</h1><div class='card'>"
              "<img src='cfg.png' class='gi' alt='CFG'"
              " onerror=\"this.style.display='none';this.nextSibling.style.display='block'\">"
              "<p style='display:none;color:var(--mu)'>Run: <code>dot -Tpng cfg.dot -o cfg.png</code></p>"
              "</div></div>\n");

    /* Symbols */
    fprintf(h,"<div id='sym' class='page'><h1>Symbol Table</h1>"
              "<div class='card'><img src='symtable.png' class='gi' alt='Sym'"
              " onerror=\"this.style.display='none';this.nextSibling.style.display='block'\">"
              "<p style='display:none;color:var(--mu)'>Run: <code>dot -Tpng symtable.dot -o symtable.png</code></p>"
              "</div><div class='card'><table><thead><tr>"
              "<th>Name</th><th>Type</th><th>Array</th><th>Const</th><th>Scope</th>"
              "</tr></thead><tbody>\n");
    for(e=cur_env;e;e=e->parent){ int b; Entry *ep;
        for(b=0;b<TABLE_SIZE;b++) for(ep=e->table[b];ep;ep=ep->next)
            fprintf(h,"<tr><td>%s</td><td><span class='badge bb'>%s</span></td>"
                      "<td>%s</td><td>%s</td><td>%d</td></tr>\n",
                      ep->name,ep->is_func?ep->ret_type:ep->type,
                      ep->is_array?"yes":"no",ep->is_const?"yes":"no",ep->scope);
    }
    fprintf(h,"</tbody></table></div></div>\n");

    /* Call graph */
    fprintf(h,"<div id='call' class='page'><h1>Call Graph</h1>"
              "<div class='card'><img src='callgraph.png' class='gi' alt='CG'"
              " onerror=\"this.style.display='none';this.nextSibling.style.display='block'\">"
              "<p style='display:none;color:var(--mu)'>Run: <code>dot -Tpng callgraph.dot -o callgraph.png</code></p>"
              "</div><div class='card'><table><thead><tr>"
              "<th>Name</th><th>Return</th><th>Params</th></tr></thead><tbody>\n");
    for(fn=func_list;fn;fn=fn->next)
        fprintf(h,"<tr><td><b>%s</b></td><td><span class='badge bp'>%s</span></td><td>%d</td></tr>\n",
                fn->name,fn->ret,fn->nparams);
    fprintf(h,"</tbody></table></div></div>\n");

    fprintf(h,"<script>\nfunction show(id,el){\n"
              "  document.querySelectorAll('.page').forEach(p=>p.classList.remove('active'));\n"
              "  document.querySelectorAll('nav a').forEach(a=>a.classList.remove('active'));\n"
              "  document.getElementById(id).classList.add('active');\n"
              "  if(el)el.classList.add('active');\n}\n</script>\n</body></html>\n");
    fclose(h);
}

/* ── stdout fallback ── */
static void print_sym(void){
    Env *e; int b;
    printf("\n=== SYMBOL TABLE ===\n%-16s %-8s %-6s %-5s\n","Name","Type","Array","Scope");
    for(e=cur_env;e;e=e->parent) for(b=0;b<TABLE_SIZE;b++){ Entry *p;
        for(p=e->table[b];p;p=p->next)
            printf("%-16s %-8s %-6s %-5d\n",p->name,p->is_func?p->ret_type:p->type,p->is_array?"[]":"",p->scope); }
    Func *f; for(f=func_list;f;f=f->next) printf("FUNC %-12s ret=%-8s params=%d\n",f->name,f->ret,f->nparams);
    printf("====================\n");
}
static void print_tac(void){
    int i; printf("\n=== TAC ===\n");
    for(i=0;i<code;i++) printf("  %4d: %s\n",i,imcode[i]);
    printf("===========\n");
}

/* ── main ── */
int main(int argc,char *argv[]){
    char cmd[400]; const char *od;
    if(argc<2){fprintf(stderr,"Usage: %s <file> [outdir]\n",argv[0]);return 1;}
    yyin=fopen(argv[1],"r"); if(!yyin){fprintf(stderr,"Cannot open %s\n",argv[1]);return 1;}
    od=argc>=3?argv[2]:"out";
    snprintf(cmd,399,"mkdir -p %s",od); system(cmd);
    push_scope();
    printf("Compiling %s...\n",argv[1]);
    yyparse();
    printf(error_flag?"\n==> REJECTED\n":"\n==> ACCEPTED\n");
    run_opts();
    print_sym(); print_tac();
    { char dp[300];
      snprintf(dp,299,"%s/symtable.dot",od); dot_sym(dp);
      snprintf(dp,299,"%s/cfg.dot",od);      dot_cfg(dp);
      snprintf(dp,299,"%s/callgraph.dot",od);dot_call(dp);
      snprintf(cmd,399,"dot -Tpng %s/symtable.dot -o %s/symtable.png 2>/dev/null",od,od); system(cmd);
      snprintf(cmd,399,"dot -Tpng %s/cfg.dot -o %s/cfg.png 2>/dev/null",od,od);           system(cmd);
      snprintf(cmd,399,"dot -Tpng %s/callgraph.dot -o %s/callgraph.png 2>/dev/null",od,od);system(cmd);
    }
    write_html(od);
    printf("[Dashboard] Open: %s/index.html\n",od);
    fclose(yyin); return 0;
}
