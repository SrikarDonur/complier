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

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

extern FILE *yyin;
extern char buffer[];
char err[1000];
int e=0;
int label=0;
char imcode[5000][5000];
int code=0;
int offset=0;
int saveoffset;

/* ─── genvar ─── */
char* genvar(){
    char *re = (char*)malloc(sizeof(char)*100);
    sprintf(re,"t%d",label++);
    return re;
}

/* ══════════════════════════════════════════════
   SYMBOL TABLE
   ══════════════════════════════════════════════ */
typedef struct Symbol{
    char name[100];
    char type[100];
    int  size;
    int  offset;
    int  dimensions[10];
    int  dim_count;
    struct Symbol *next;
} Symbol;

typedef struct TableEntry {
    char         *key;
    Symbol       *value;
    struct TableEntry *next;
} TableEntry;

typedef struct Table {
    TableEntry **buckets;
    int          size;
} Table;

#define TABLE_SIZE 501

unsigned int hash(const char *key){
    unsigned int h=0;
    while(*key) h=(h<<5)+*key++;
    return h%TABLE_SIZE;
}

Table* create_table(){
    Table *t=malloc(sizeof(Table));
    t->buckets=calloc(TABLE_SIZE,sizeof(TableEntry*));
    t->size=TABLE_SIZE;
    return t;
}

void put(Table *table,const char *key,Symbol *sym){
    unsigned int idx=hash(key);
    TableEntry *e=malloc(sizeof(TableEntry));
    e->key=strdup(key); e->value=sym; e->next=table->buckets[idx];
    table->buckets[idx]=e;
}

Symbol* get(Table *table,const char *key){
    unsigned int idx=hash(key);
    TableEntry *e=table->buckets[idx];
    while(e){ if(!strcmp(e->key,key)) return e->value; e=e->next; }
    return NULL;
}

typedef struct Env {
    struct Env  *prev;
    int          prev_offset;
    Table       *table;
} Env;

Env *envs[500]; int env_count=0;

Env* create_env(Env *prev,int off){
    Env *env=malloc(sizeof(Env));
    env->prev=prev; env->table=create_table(); env->prev_offset=off;
    envs[env_count++]=env;
    return env;
}

Symbol* env_get(Env *env,const char *key){
    for(Env *e=env;e;e=e->prev){
        Symbol *f=get(e->table,key);
        if(f) return f;
    }
    return NULL;
}

Env *top=NULL;

Symbol* createSymbol(char *name){
    Symbol *s=malloc(sizeof(Symbol));
    memset(s,0,sizeof(Symbol));
    strcpy(s->name,name);
    return s;
}

/* ══════════════════════════════════════════════
   FUNCTION TABLE
   ══════════════════════════════════════════════ */
typedef struct Param {
    char name[100]; char type[100]; struct Param *next;
} Param;

typedef struct Function {
    char name[100]; char return_type[100];
    Param *params;  int param_count;
    struct Function *next;
} Function;

Function *func_list=NULL;

Function* createFunction(char *name,char *ret){
    Function *f=malloc(sizeof(Function));
    strcpy(f->name,name); strcpy(f->return_type,ret);
    f->params=NULL; f->param_count=0; f->next=NULL;
    return f;
}

void addFunction(Function *f){ f->next=func_list; func_list=f; }

Function* findFunction(char *name){
    for(Function *f=func_list;f;f=f->next)
        if(!strcmp(f->name,name)) return f;
    return NULL;
}

/* ══════════════════════════════════════════════
   HELPER STRUCTS / NODES
   ══════════════════════════════════════════════ */
struct Node{ struct Node *next; int addr; };
struct Node* createNode(int addr){
    struct Node *n=malloc(sizeof(struct Node));
    n->next=NULL; n->addr=addr; return n;
}
struct Node* merge(struct Node *a,struct Node *b){
    if(!a) return b; if(!b) return a;
    struct Node *t=a; while(t->next) t=t->next; t->next=b; return a;
}
void backpatch(struct Node *a,int addr){
    while(a){
        int len=strlen(imcode[a->addr]);
        if(imcode[a->addr][len-1]!='\n')
            sprintf(imcode[a->addr]+len,"%d\n",addr);
        a=a->next;
    }
}

struct Expr {
    char str[1000]; char type[100]; int lv; int str_len;
    struct Expr *next;
};
struct Expr* createExpr(){
    struct Expr *e=malloc(sizeof(struct Expr));
    memset(e,0,sizeof(struct Expr));
    return e;
}

struct BoolNode {
    struct Node *T,*F,*N,*B,*C;
};
struct BoolNode* createBoolNode(){
    struct BoolNode *n=malloc(sizeof(struct BoolNode));
    n->T=n->F=n->N=n->B=n->C=NULL;
    return n;
}

struct Type { char str[1000]; int size; };
struct Type* createType(){ return malloc(sizeof(struct Type)); }

struct Decl {
    char key[1000]; char type[1000]; char lt[100]; char op[1000];
    int size; int is_literal; int re; int str_len;
    struct Decl *next;
};
struct Decl* createDecl(char *key){
    struct Decl *d=malloc(sizeof(struct Decl));
    memset(d,0,sizeof(struct Decl));
    strcpy(d->key,key); return d;
}

struct Subscript { char indices[1000]; int count; };
struct Subscript* createSubscript(){
    struct Subscript *s=malloc(sizeof(struct Subscript));
    strcpy(s->indices,""); s->count=0; return s;
}

/* ══════════════════════════════════════════════
   TYPE UTILITIES
   ══════════════════════════════════════════════ */
int isFloatingType(char *t){
    return !strcmp(t,"float")||!strcmp(t,"double");
}
int getTypeRank(char *t){
    if(!strcmp(t,"char"))   return 1;
    if(!strcmp(t,"short"))  return 2;
    if(!strcmp(t,"int"))    return 3;
    if(!strcmp(t,"long"))   return 4;
    if(!strcmp(t,"float"))  return 5;
    if(!strcmp(t,"double")) return 6;
    return 0;
}
char* promoteType(char *t1,char *t2){
    return (getTypeRank(t1)>getTypeRank(t2))?t1:t2;
}
char* getBaseType(char *type_str){
    static char base[100];
    char *b=strchr(type_str,'[');
    if(b){ int l=b-type_str; strncpy(base,type_str,l); base[l]='\0'; return base; }
    return type_str;
}
int checkfloat(char *t){ while(*t){ if(*t=='.') return 1; t++; } return 0; }
int isNumericConstant(char *str){
    if(!str||!*str) return 0;
    char *p=str; if(*p=='-'||*p=='+') p++;
    int d=0,dot=0;
    while(*p){ if(isdigit(*p)) d=1; else if(*p=='.'&&!dot) dot=1; else return 0; p++; }
    return d;
}
int isLiteral(char *str){
    if(!str||!*str) return 0;
    return (isdigit(str[0])||(str[0]=='-'&&isdigit(str[1]))||(str[0]=='.'&&isdigit(str[1])));
}

void checkType(struct Expr *op1,struct Expr *op2,char *opr1,char *opr2,char *type){
    char *b1=getBaseType(op1->type), *b2=getBaseType(op2->type);
    if(!strcmp(b1,b2)){ strcpy(type,b1); strcpy(opr1,""); strcpy(opr2,""); return; }
    char *promoted=promoteType(b1,b2); strcpy(type,promoted);
    if(strcmp(b1,promoted)){ char *t=genvar(); strcpy(opr1,t);
        sprintf(imcode[code],"%d %s = (%s) %s\n",code,opr1,promoted,op1->str); code++; }
    else strcpy(opr1,"");
    if(strcmp(b2,promoted)){ char *t=genvar(); strcpy(opr2,t);
        sprintf(imcode[code],"%d %s = (%s) %s\n",code,opr2,promoted,op2->str); code++; }
    else strcpy(opr2,"");
}

/* ══════════════════════════════════════════════
   ARRAY OFFSET CALCULATION
   ══════════════════════════════════════════════ */
char* calculateArrayOffset(Symbol *sym,struct Subscript *sub,char *base_name){
    if(sym->dim_count==0) return base_name;
    char indices_copy[1000]; strcpy(indices_copy,sub->indices);
    char *idx_list[10]; int idx_count=0;
    char *ptr=indices_copy;
    while(*ptr){
        if(*ptr=='['){ ptr++; idx_list[idx_count++]=ptr;
            while(*ptr&&*ptr!=']') ptr++;
            if(*ptr==']') *ptr='\0'; ptr++; }
        else ptr++;
    }
    int elem_size=4;
    if(strstr(sym->type,"char"))  elem_size=1;
    else if(strstr(sym->type,"short")) elem_size=2;
    else if(strstr(sym->type,"long")||strstr(sym->type,"double")) elem_size=8;

    /* constant-index optimisation */
    int all_const=1;
    for(int i=0;i<idx_count;i++) if(!isNumericConstant(idx_list[i])){ all_const=0; break; }
    if(all_const){
        int total=0,mul=1;
        for(int i=sym->dim_count-1;i>=0;i--){
            if(i<idx_count) total+=atoi(idx_list[i])*mul;
            if(i>0) mul*=sym->dimensions[i];
        }
        total*=elem_size;
        char *result=genvar(); sprintf(result,"%d",total); return result;
    }
    char *result=genvar();
    if(sym->dim_count==1){
        sprintf(imcode[code],"%d %s = %s * %d\n",code,result,idx_list[0],elem_size); code++;
        return result;
    }
    char *running=genvar();
    sprintf(imcode[code],"%d %s = %s\n",code,running,idx_list[0]); code++;
    for(int i=1;i<idx_count;i++){
        int mul=1; for(int j=i;j<sym->dim_count;j++) mul*=sym->dimensions[j];
        char *t1=genvar();
        sprintf(imcode[code],"%d %s = %s * %d\n",code,t1,running,mul); code++;
        char *t2=genvar();
        sprintf(imcode[code],"%d %s = %s + %s\n",code,t2,t1,idx_list[i]); code++;
        strcpy(running,t2);
    }
    sprintf(imcode[code],"%d %s = %s * %d\n",code,result,running,elem_size); code++;
    return result;
}

/* ══════════════════════════════════════════════
   OPTIMIZATIONS  (3 basic passes)
   ══════════════════════════════════════════════ */

/* 1. Constant Folding */
void constantFolding(){
    for(int i=0;i<code;i++){
        if(strstr(imcode[i],"// DEAD")) continue;
        char line[5000]; strcpy(line,imcode[i]);
        int ln; char res[100],op1[100],op[10],op2[100];
        if(sscanf(line,"%d %s = %s %s %s",&ln,res,op1,op,op2)==5
           && isNumericConstant(op1) && isNumericConstant(op2)){
            double v1=atof(op1),v2=atof(op2),r=0; int ok=1;
            int isfloat=(strchr(op1,'.')||strchr(op2,'.'));
            if(!strcmp(op,"+"))  r=v1+v2;
            else if(!strcmp(op,"-"))  r=v1-v2;
            else if(!strcmp(op,"*"))  r=v1*v2;
            else if(!strcmp(op,"/")){ if(v2==0){ok=0;}else{r=v1/v2; if(!isfloat&&r!=(int)r) isfloat=1;} }
            else if(!strcmp(op,"%")){ if(v2==0||isfloat) ok=0; else r=(int)v1%(int)v2; }
            else ok=0;
            if(ok){
                if(isfloat) sprintf(imcode[i],"%d %s = %g\n",ln,res,r);
                else        sprintf(imcode[i],"%d %s = %d\n",ln,res,(int)r);
            }
        }
    }
}

/* 2. Algebraic Simplification */
void algebraicSimplification(){
    for(int i=0;i<code;i++){
        if(strstr(imcode[i],"// DEAD")) continue;
        char line[5000]; strcpy(line,imcode[i]);
        int ln; char res[100],op1[100],op[10],op2[100];
        if(sscanf(line,"%d %s = %s %s %s",&ln,res,op1,op,op2)!=5) continue;
        if(!strcmp(op,"*")&&!strcmp(op2,"1")){ sprintf(imcode[i],"%d %s = %s\n",ln,res,op1); continue; }
        if(!strcmp(op,"*")&&!strcmp(op1,"1")){ sprintf(imcode[i],"%d %s = %s\n",ln,res,op2); continue; }
        if(!strcmp(op,"*")&&(!strcmp(op2,"0")||!strcmp(op1,"0"))){ sprintf(imcode[i],"%d %s = 0\n",ln,res); continue; }
        if((!strcmp(op,"+")||!strcmp(op,"-"))&&!strcmp(op2,"0")){ sprintf(imcode[i],"%d %s = %s\n",ln,res,op1); continue; }
        if(!strcmp(op,"+")&&!strcmp(op1,"0")){ sprintf(imcode[i],"%d %s = %s\n",ln,res,op2); continue; }
        if(!strcmp(op,"/")&&!strcmp(op2,"1")){ sprintf(imcode[i],"%d %s = %s\n",ln,res,op1); continue; }
        if(!strcmp(op,"-")&&!strcmp(op1,op2)){ sprintf(imcode[i],"%d %s = 0\n",ln,res); continue; }
    }
}

/* 3. Dead Code Elimination (after unconditional goto / return) */
void eliminateDeadCode(){
    int is_target[5000]={0};
    for(int i=0;i<code;i++){
        if(strstr(imcode[i],"goto")){
            char *gp=strstr(imcode[i],"goto"); char *p=gp+4;
            while(*p==' '||*p=='\t') p++;
            if(isdigit(*p)){ int t=atoi(p); if(t>=0&&t<code) is_target[t]=1; }
        }
    }
    for(int i=0;i<code;i++){
        if(strstr(imcode[i],"// DEAD CODE:")) continue;
        int uncond=0;
        if(strstr(imcode[i],"Return")) uncond=1;
        else if(strstr(imcode[i],"goto")){
            char *ip=strstr(imcode[i],"if"); char *gp=strstr(imcode[i],"goto");
            if(gp&&(!ip||ip>gp)) uncond=1;
        }
        if(uncond){
            int j=i+1;
            while(j<code){
                if(strstr(imcode[j],"BeginFunc")||strstr(imcode[j],"EndFunc")) break;
                if(is_target[j]) break;
                if(!strstr(imcode[j],"// DEAD CODE:")){
                    char orig[5000]; strcpy(orig,imcode[j]);
                    char *sp=strchr(orig,' ');
                    if(sp) sprintf(imcode[j],"%d // DEAD CODE: %s",j,sp+1);
                }
                j++;
            }
        }
    }
}

/* ══════════════════════════════════════════════
   PRINT SYMBOL TABLE
   ══════════════════════════════════════════════ */
void print_table(Table *table){
    for(int i=0;i<table->size;i++){
        TableEntry *e=table->buckets[i];
        while(e){ printf("  offset=%-4d  %-15s  %s\n",e->value->offset,e->value->name,e->value->type); e=e->next; }
    }
}
void print_all_envs(){
    printf("\n\nStorage Layout\n");
    for(int i=0;i<env_count;i++){ printf("\n-- Scope %d --\n",i); print_table(envs[i]->table); }
}


#line 463 "parser.tab.c"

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
  YYSYMBOL_3_ = 3,                         /* '!'  */
  YYSYMBOL_4_ = 4,                         /* '+'  */
  YYSYMBOL_5_ = 5,                         /* '-'  */
  YYSYMBOL_6_ = 6,                         /* '/'  */
  YYSYMBOL_7_ = 7,                         /* '*'  */
  YYSYMBOL_8_ = 8,                         /* '%'  */
  YYSYMBOL_9_ = 9,                         /* '('  */
  YYSYMBOL_10_ = 10,                       /* ')'  */
  YYSYMBOL_UMINUS = 11,                    /* UMINUS  */
  YYSYMBOL_12_ = 12,                       /* '$'  */
  YYSYMBOL_BREAK = 13,                     /* BREAK  */
  YYSYMBOL_CONTINUE = 14,                  /* CONTINUE  */
  YYSYMBOL_FOR = 15,                       /* FOR  */
  YYSYMBOL_DO = 16,                        /* DO  */
  YYSYMBOL_IDEN = 17,                      /* IDEN  */
  YYSYMBOL_NUM = 18,                       /* NUM  */
  YYSYMBOL_PASN = 19,                      /* PASN  */
  YYSYMBOL_MASN = 20,                      /* MASN  */
  YYSYMBOL_DASN = 21,                      /* DASN  */
  YYSYMBOL_SASN = 22,                      /* SASN  */
  YYSYMBOL_INC = 23,                       /* INC  */
  YYSYMBOL_DEC = 24,                       /* DEC  */
  YYSYMBOL_LT = 25,                        /* LT  */
  YYSYMBOL_GT = 26,                        /* GT  */
  YYSYMBOL_LE = 27,                        /* LE  */
  YYSYMBOL_GE = 28,                        /* GE  */
  YYSYMBOL_NE = 29,                        /* NE  */
  YYSYMBOL_OR = 30,                        /* OR  */
  YYSYMBOL_AND = 31,                       /* AND  */
  YYSYMBOL_EQ = 32,                        /* EQ  */
  YYSYMBOL_IF = 33,                        /* IF  */
  YYSYMBOL_ELSE = 34,                      /* ELSE  */
  YYSYMBOL_TR = 35,                        /* TR  */
  YYSYMBOL_FL = 36,                        /* FL  */
  YYSYMBOL_WHILE = 37,                     /* WHILE  */
  YYSYMBOL_INT = 38,                       /* INT  */
  YYSYMBOL_FLOAT = 39,                     /* FLOAT  */
  YYSYMBOL_CHAR = 40,                      /* CHAR  */
  YYSYMBOL_CHARR = 41,                     /* CHARR  */
  YYSYMBOL_STRING = 42,                    /* STRING  */
  YYSYMBOL_CONST = 43,                     /* CONST  */
  YYSYMBOL_SHORT = 44,                     /* SHORT  */
  YYSYMBOL_LONG = 45,                      /* LONG  */
  YYSYMBOL_DOUBLE = 46,                    /* DOUBLE  */
  YYSYMBOL_VOID = 47,                      /* VOID  */
  YYSYMBOL_BOOL = 48,                      /* BOOL  */
  YYSYMBOL_PRINT = 49,                     /* PRINT  */
  YYSYMBOL_INPUT = 50,                     /* INPUT  */
  YYSYMBOL_SIZEOF = 51,                    /* SIZEOF  */
  YYSYMBOL_GOTO = 52,                      /* GOTO  */
  YYSYMBOL_SWITCH = 53,                    /* SWITCH  */
  YYSYMBOL_CASE = 54,                      /* CASE  */
  YYSYMBOL_DEFAULT = 55,                   /* DEFAULT  */
  YYSYMBOL_FUNCTION = 56,                  /* FUNCTION  */
  YYSYMBOL_RETURN = 57,                    /* RETURN  */
  YYSYMBOL_CALL = 58,                      /* CALL  */
  YYSYMBOL_MEOF = 59,                      /* MEOF  */
  YYSYMBOL_BANDASN = 60,                   /* BANDASN  */
  YYSYMBOL_BORASN = 61,                    /* BORASN  */
  YYSYMBOL_BXORASN = 62,                   /* BXORASN  */
  YYSYMBOL_LSHIFTASN = 63,                 /* LSHIFTASN  */
  YYSYMBOL_RSHIFTASN = 64,                 /* RSHIFTASN  */
  YYSYMBOL_65_ = 65,                       /* '{'  */
  YYSYMBOL_66_ = 66,                       /* '}'  */
  YYSYMBOL_67_ = 67,                       /* ','  */
  YYSYMBOL_68_ = 68,                       /* ':'  */
  YYSYMBOL_69_ = 69,                       /* '='  */
  YYSYMBOL_70_ = 70,                       /* '['  */
  YYSYMBOL_71_ = 71,                       /* ']'  */
  YYSYMBOL_YYACCEPT = 72,                  /* $accept  */
  YYSYMBOL_S = 73,                         /* S  */
  YYSYMBOL_74_1 = 74,                      /* $@1  */
  YYSYMBOL_PROGRAM = 75,                   /* PROGRAM  */
  YYSYMBOL_FUNDECL = 76,                   /* FUNDECL  */
  YYSYMBOL_77_2 = 77,                      /* $@2  */
  YYSYMBOL_PARAMLIST = 78,                 /* PARAMLIST  */
  YYSYMBOL_STMNTS = 79,                    /* STMNTS  */
  YYSYMBOL_A = 80,                         /* A  */
  YYSYMBOL_81_3 = 81,                      /* $@3  */
  YYSYMBOL_82_4 = 82,                      /* $@4  */
  YYSYMBOL_83_5 = 83,                      /* $@5  */
  YYSYMBOL_CASE_LIST = 84,                 /* CASE_LIST  */
  YYSYMBOL_CASE_ITEM = 85,                 /* CASE_ITEM  */
  YYSYMBOL_86_6 = 86,                      /* @6  */
  YYSYMBOL_CASE_EXPR = 87,                 /* CASE_EXPR  */
  YYSYMBOL_DECLSTATEMENT = 88,             /* DECLSTATEMENT  */
  YYSYMBOL_DECLLIST = 89,                  /* DECLLIST  */
  YYSYMBOL_INIT_LIST = 90,                 /* INIT_LIST  */
  YYSYMBOL_INDEX = 91,                     /* INDEX  */
  YYSYMBOL_TYPE = 92,                      /* TYPE  */
  YYSYMBOL_BOOLEXPR = 93,                  /* BOOLEXPR  */
  YYSYMBOL_M = 94,                         /* M  */
  YYSYMBOL_NN = 95,                        /* NN  */
  YYSYMBOL_ASSGN = 96,                     /* ASSGN  */
  YYSYMBOL_ASNEXPR = 97,                   /* ASNEXPR  */
  YYSYMBOL_EXPR = 98,                      /* EXPR  */
  YYSYMBOL_FUNCALL = 99,                   /* FUNCALL  */
  YYSYMBOL_ARGLIST = 100,                  /* ARGLIST  */
  YYSYMBOL_SUBSCRIPTS = 101,               /* SUBSCRIPTS  */
  YYSYMBOL_OPR = 102,                      /* OPR  */
  YYSYMBOL_UN = 103,                       /* UN  */
  YYSYMBOL_TERM = 104                      /* TERM  */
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
#define YYFINAL  6
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   594

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  72
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  33
/* YYNRULES -- Number of rules.  */
#define YYNRULES  112
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  241

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   310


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
       2,     2,     2,     3,     2,     2,    12,     8,     2,     2,
       9,    10,     7,     4,    67,     5,     2,     6,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    68,     2,
       2,    69,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    70,     2,    71,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    65,     2,    66,     2,     2,     2,     2,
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
       2,     2,     2,     2,     2,     2,     1,     2,    11,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    45,    46,    47,    48,    49,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    59,    60,    61,    62,    63,
      64
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   441,   441,   441,   458,   459,   463,   464,   465,   473,
     472,   512,   514,   516,   522,   524,   529,   531,   534,   535,
     537,   547,   558,   559,   562,   565,   570,   575,   581,   580,
     587,   587,   594,   594,   597,   599,   600,   604,   606,   611,
     610,   621,   624,   626,   633,   692,   697,   702,   705,   709,
     713,   716,   719,   724,   731,   732,   735,   738,   747,   748,
     749,   750,   751,   752,   753,   754,   761,   762,   763,   764,
     765,   768,   771,   774,   777,   780,   783,   785,   789,   790,
     796,   797,   798,   799,   800,   804,   823,   829,   835,   841,
     847,   854,   855,   865,   866,   873,   890,   903,   904,   911,
     912,   916,   916,   917,   917,   917,   920,   923,   928,   931,
     940,   950,   960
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
  "\"end of file\"", "error", "\"invalid token\"", "'!'", "'+'", "'-'",
  "'/'", "'*'", "'%'", "'('", "')'", "UMINUS", "'$'", "BREAK", "CONTINUE",
  "FOR", "DO", "IDEN", "NUM", "PASN", "MASN", "DASN", "SASN", "INC", "DEC",
  "LT", "GT", "LE", "GE", "NE", "OR", "AND", "EQ", "IF", "ELSE", "TR",
  "FL", "WHILE", "INT", "FLOAT", "CHAR", "CHARR", "STRING", "CONST",
  "SHORT", "LONG", "DOUBLE", "VOID", "BOOL", "PRINT", "INPUT", "SIZEOF",
  "GOTO", "SWITCH", "CASE", "DEFAULT", "FUNCTION", "RETURN", "CALL",
  "MEOF", "BANDASN", "BORASN", "BXORASN", "LSHIFTASN", "RSHIFTASN", "'{'",
  "'}'", "','", "':'", "'='", "'['", "']'", "$accept", "S", "$@1",
  "PROGRAM", "FUNDECL", "$@2", "PARAMLIST", "STMNTS", "A", "$@3", "$@4",
  "$@5", "CASE_LIST", "CASE_ITEM", "@6", "CASE_EXPR", "DECLSTATEMENT",
  "DECLLIST", "INIT_LIST", "INDEX", "TYPE", "BOOLEXPR", "M", "NN", "ASSGN",
  "ASNEXPR", "EXPR", "FUNCALL", "ARGLIST", "SUBSCRIPTS", "OPR", "UN",
  "TERM", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-97)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-42)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     243,   -57,   -97,    10,   357,   -97,   -97,   -97,   -97,   507,
       4,     7,    13,   -97,   153,    46,   -97,   -97,   -97,   -97,
     -97,   -97,   225,   -97,   -97,   -97,   -97,    49,    58,    72,
     225,   477,    45,   -14,   -97,   300,    29,   -97,   -97,    75,
       3,   210,   -97,   149,   -97,    90,   314,   -97,   -97,    94,
     412,   -97,   -97,   -97,   192,   103,   -97,    94,    94,    94,
      88,   -97,   231,   109,   -97,   412,    65,   -97,   412,   -97,
     101,    53,    73,   -97,    94,    94,    94,    94,    94,   -97,
     -97,   -97,   -97,   -97,   -97,    94,    83,   -97,   157,    94,
     -97,   170,    64,   147,   192,   463,   -97,   -97,    -1,   562,
     192,   321,   371,   378,   176,   -97,     8,   122,   -97,   -97,
      75,    94,   171,    89,   132,   -97,   -97,   213,   213,   -97,
     -97,   -97,   426,    94,   128,   -97,   -97,   -97,   -97,   -97,
      43,   532,   -97,   -97,   -97,    94,    94,    94,    94,    94,
      94,    79,   180,   187,   137,   225,   -97,    40,   193,   -97,
     -97,   123,   134,    75,   142,   -97,    30,    94,   192,   201,
     -97,   412,   192,   192,   426,   426,   426,   426,   426,   426,
     -97,   -97,   -97,   -97,   215,   194,    94,   -97,    75,   156,
     -97,    94,   -97,    35,    92,   192,   189,   209,   -97,   412,
     125,   -97,   174,   -97,   -97,   -97,   179,   141,   -97,   -97,
     124,   -97,   -97,   -10,   178,   183,   185,   177,   225,   186,
      94,    94,   242,   -97,   -97,   -97,   205,   -97,   -97,   125,
     412,   -97,    75,   -97,   -97,   -97,   412,   -97,   412,   -97,
     196,   -97,   245,   -97,   412,     9,   -97,   -97,    96,   412,
     -97
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     4,     0,   105,     5,     1,   104,   103,   105,
       0,     0,     0,    78,     0,     0,    78,    58,    59,    60,
     108,   106,     0,    61,    62,    63,    64,     0,     0,     0,
       0,   105,     0,    32,    78,   105,    78,    78,    36,     0,
       0,     0,    93,     0,    94,     0,     0,    16,    17,   105,
     105,   101,   102,   112,   105,     0,    65,   105,   105,   105,
       0,    19,     0,     0,    34,   105,     0,     6,   105,    15,
      46,     0,     0,    22,   105,   105,   105,   105,   105,    35,
      81,    82,    83,    84,    80,   105,   109,   107,     0,   105,
      91,     0,     0,     0,   105,   105,    76,    77,     0,     0,
     105,     0,     0,     0,     0,    18,   105,    78,     3,    14,
       0,   105,     0,    50,     0,    44,    23,    86,    87,    89,
      88,    90,    85,   105,   110,   111,    92,    78,    78,    68,
       0,     0,    78,    78,    78,   105,   105,   105,   105,   105,
     105,     0,     0,     0,     0,    13,    96,    98,     0,    33,
      47,    48,     0,     0,     0,    45,     0,   105,   105,     0,
      69,   105,   105,   105,    70,    71,    74,    75,    73,    72,
      78,    20,    21,    30,     0,     0,   105,    95,     0,    56,
      51,   105,    99,     0,     0,   105,    24,    66,    67,   105,
       0,     9,    12,    97,    49,    57,     0,    55,   100,    78,
       0,    79,    26,     0,     0,     0,    78,     0,    13,    52,
     105,   105,     0,    78,    42,    43,     0,    78,    31,     0,
     105,    11,     0,    54,    28,    27,   105,    39,   105,    37,
      78,    53,     0,    25,   105,    78,    10,    78,    78,   105,
      29
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
     -97,   -97,   -97,   239,   -97,   -97,    67,   -59,   -45,   -97,
     -97,   -97,    59,   -97,   -97,   -97,   -97,   -96,    81,    98,
      -2,   -68,   -13,   -97,   -97,   -48,     2,   -97,   118,   -97,
     252,   -97,   -97
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     3,     4,    34,    35,   207,   174,    36,    37,   232,
     190,    65,   205,   206,   234,   216,    38,    71,   196,   113,
      39,    98,    68,   213,    85,    40,    41,    42,   148,   124,
      53,    43,    44
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      50,    91,     5,    55,    72,    93,   107,    45,   214,   132,
       6,    46,     7,     8,   150,    73,    47,     9,   146,    48,
      56,    66,    49,   109,    69,    14,   129,   130,    60,   133,
     134,   215,   141,    62,    74,    75,    76,    77,    78,    74,
      75,    76,    77,    78,    74,    75,    76,    77,    78,    20,
      21,    92,    64,   160,   114,    54,    99,   180,    57,   101,
     102,   103,    63,   -41,   -41,   115,    32,    58,    74,    75,
      76,    77,    78,   133,   134,   -41,   117,   118,   119,   120,
     121,    59,   194,    80,    81,    82,    83,   122,    -7,   170,
     184,   126,    70,    45,   187,   188,    99,   131,     7,     8,
      89,   182,    99,     9,   199,   104,   198,   176,   147,   133,
     134,    14,   100,   151,   158,   159,   186,   200,   106,   161,
     162,   163,   133,   134,   108,   156,   231,    74,    75,    76,
      77,    78,   116,    84,   212,    20,    21,   164,   165,   166,
     167,   168,   169,   175,   202,    74,    75,    76,    77,    78,
     -40,   -40,    32,   123,   133,   134,   153,   189,   154,   183,
      99,   230,   -40,   224,    99,    99,    86,    87,   110,   235,
     111,   112,    51,    52,   125,   238,    51,    52,   147,   203,
     204,   233,   127,   197,   128,   145,   211,    99,   149,   152,
     178,   155,   171,   219,   240,    94,     7,     8,   157,   172,
     226,    95,   173,   177,   228,   179,   175,   181,   210,    14,
     185,   192,   197,    92,    74,    75,    76,    77,    78,    76,
      77,    78,    79,   201,   239,   191,   112,    96,    97,    80,
      81,    82,    83,    20,    21,    74,    75,    76,    77,    78,
     134,   208,   220,   105,     1,   209,   217,    -2,    -2,   218,
      32,   -38,    -2,   222,   225,   237,    -2,    -2,    -2,    -2,
      -2,    -2,   236,    17,    18,    19,    -2,    -2,    22,    23,
      24,    25,    26,   227,    67,   221,    -2,   195,   229,    84,
      -2,    -2,    -2,    -2,    -2,    -2,    -2,    -2,    -2,    -2,
      -2,   223,    -2,    -2,   193,    88,    -2,     0,     0,    -2,
      -2,    -2,     2,     0,     7,     8,     0,     0,    -2,     9,
       0,     0,     0,    10,    11,    12,    13,    14,    74,    75,
      76,    77,    78,     0,    90,    74,    75,    76,    77,    78,
       0,   142,     0,    15,     0,     0,     0,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,     0,    27,
      28,     0,     0,    29,     0,     0,    30,    31,    32,    -8,
       0,     7,     8,     0,     0,    33,     9,     0,     0,     0,
      10,    11,    12,    13,    14,    74,    75,    76,    77,    78,
       0,   143,    74,    75,    76,    77,    78,     0,   144,     0,
      15,     0,     0,     0,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,     0,    27,    28,     0,     0,
      29,     0,     0,    30,    31,    32,     7,     8,     0,     0,
       0,     9,    33,     0,     0,    10,    11,    12,    13,    14,
      74,    75,    76,    77,    78,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    15,     0,     0,     0,    16,
      17,    18,    19,    20,    21,    22,    23,    24,    25,    26,
       0,    27,    28,     0,     0,    29,    94,     7,     8,    31,
      32,     0,    95,     0,     0,     0,     0,    33,     0,     0,
      14,     7,     8,     0,     0,     0,     9,     0,     0,    61,
       0,     0,     0,     0,    14,     0,     0,     0,    96,    97,
       0,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,     7,     8,     0,     0,     0,     9,     0,    20,    21,
       0,    32,     0,     0,    14,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    32,    74,    75,    76,    77,
      78,     0,    90,     0,     0,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,     0,     0,   135,   136,   137,
     138,   139,     0,     0,   140,    32,    74,    75,    76,    77,
      78,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   135,   136,   137,
     138,   139,     0,     0,   140
};

static const yytype_int16 yycheck[] =
{
      13,    49,    59,    16,     1,    50,    65,     9,    18,    10,
       0,     9,     4,     5,   110,    12,    12,     9,    10,    12,
      22,    34,     9,    68,    37,    17,    94,    95,    30,    30,
      31,    41,   100,    31,     4,     5,     6,     7,     8,     4,
       5,     6,     7,     8,     4,     5,     6,     7,     8,    41,
      42,    49,    66,    10,     1,     9,    54,   153,     9,    57,
      58,    59,    17,    54,    55,    12,    58,     9,     4,     5,
       6,     7,     8,    30,    31,    66,    74,    75,    76,    77,
      78,     9,   178,    19,    20,    21,    22,    85,    59,    10,
     158,    89,    17,    95,   162,   163,    94,    95,     4,     5,
      10,    71,   100,     9,    12,    17,    71,    67,   106,    30,
      31,    17,     9,   111,   127,   128,   161,   185,     9,   132,
     133,   134,    30,    31,    59,   123,   222,     4,     5,     6,
       7,     8,    59,    69,    10,    41,    42,   135,   136,   137,
     138,   139,   140,   145,   189,     4,     5,     6,     7,     8,
      54,    55,    58,    70,    30,    31,    67,   170,    69,   157,
     158,   220,    66,   211,   162,   163,    17,    18,    67,   228,
      69,    70,    23,    24,    17,   234,    23,    24,   176,    54,
      55,   226,    12,   181,    37,     9,   199,   185,    66,    18,
      67,    59,    12,   206,   239,     3,     4,     5,    70,    12,
     213,     9,    65,    10,   217,    71,   208,    65,    67,    17,
       9,    17,   210,   211,     4,     5,     6,     7,     8,     6,
       7,     8,    12,    34,   237,    10,    70,    35,    36,    19,
      20,    21,    22,    41,    42,     4,     5,     6,     7,     8,
      31,    67,    65,    12,     1,    66,    68,     4,     5,    66,
      58,    66,     9,    67,    12,    10,    13,    14,    15,    16,
      17,    18,    66,    38,    39,    40,    23,    24,    43,    44,
      45,    46,    47,    68,    35,   208,    33,   179,   219,    69,
      37,    38,    39,    40,    41,    42,    43,    44,    45,    46,
      47,   210,    49,    50,   176,    43,    53,    -1,    -1,    56,
      57,    58,    59,    -1,     4,     5,    -1,    -1,    65,     9,
      -1,    -1,    -1,    13,    14,    15,    16,    17,     4,     5,
       6,     7,     8,    -1,    10,     4,     5,     6,     7,     8,
      -1,    10,    -1,    33,    -1,    -1,    -1,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    47,    -1,    49,
      50,    -1,    -1,    53,    -1,    -1,    56,    57,    58,    59,
      -1,     4,     5,    -1,    -1,    65,     9,    -1,    -1,    -1,
      13,    14,    15,    16,    17,     4,     5,     6,     7,     8,
      -1,    10,     4,     5,     6,     7,     8,    -1,    10,    -1,
      33,    -1,    -1,    -1,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    46,    47,    -1,    49,    50,    -1,    -1,
      53,    -1,    -1,    56,    57,    58,     4,     5,    -1,    -1,
      -1,     9,    65,    -1,    -1,    13,    14,    15,    16,    17,
       4,     5,     6,     7,     8,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    33,    -1,    -1,    -1,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    46,    47,
      -1,    49,    50,    -1,    -1,    53,     3,     4,     5,    57,
      58,    -1,     9,    -1,    -1,    -1,    -1,    65,    -1,    -1,
      17,     4,     5,    -1,    -1,    -1,     9,    -1,    -1,    12,
      -1,    -1,    -1,    -1,    17,    -1,    -1,    -1,    35,    36,
      -1,    38,    39,    40,    41,    42,    43,    44,    45,    46,
      47,     4,     5,    -1,    -1,    -1,     9,    -1,    41,    42,
      -1,    58,    -1,    -1,    17,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    58,     4,     5,     6,     7,
       8,    -1,    10,    -1,    -1,    38,    39,    40,    41,    42,
      43,    44,    45,    46,    47,    -1,    -1,    25,    26,    27,
      28,    29,    -1,    -1,    32,    58,     4,     5,     6,     7,
       8,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    25,    26,    27,
      28,    29,    -1,    -1,    32
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     1,    59,    73,    74,    59,     0,     4,     5,     9,
      13,    14,    15,    16,    17,    33,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    47,    49,    50,    53,
      56,    57,    58,    65,    75,    76,    79,    80,    88,    92,
      97,    98,    99,   103,   104,    92,    98,    12,    12,     9,
      94,    23,    24,   102,     9,    94,    92,     9,     9,     9,
      92,    12,    98,    17,    66,    83,    94,    75,    94,    94,
      17,    89,     1,    12,     4,     5,     6,     7,     8,    12,
      19,    20,    21,    22,    69,    96,    17,    18,   102,    10,
      10,    97,    98,    80,     3,     9,    35,    36,    93,    98,
       9,    98,    98,    98,    17,    12,     9,    79,    59,    80,
      67,    69,    70,    91,     1,    12,    59,    98,    98,    98,
      98,    98,    98,    70,   101,    17,    98,    12,    37,    93,
      93,    98,    10,    30,    31,    25,    26,    27,    28,    29,
      32,    93,    10,    10,    10,     9,    10,    98,   100,    66,
      89,    98,    18,    67,    69,    59,    98,    70,    94,    94,
      10,    94,    94,    94,    98,    98,    98,    98,    98,    98,
      10,    12,    12,    65,    78,    92,    67,    10,    67,    71,
      89,    65,    71,    98,    93,     9,    80,    93,    93,    94,
      82,    10,    17,   100,    89,    91,    90,    98,    71,    12,
      93,    34,    80,    54,    55,    84,    85,    77,    67,    66,
      67,    94,    10,    95,    18,    41,    87,    68,    66,    94,
      65,    78,    67,    90,    97,    12,    94,    68,    94,    84,
      79,    89,    81,    80,    86,    79,    66,    10,    79,    94,
      80
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    72,    74,    73,    73,    73,    75,    75,    75,    77,
      76,    78,    78,    78,    79,    79,    80,    80,    80,    80,
      80,    80,    80,    80,    80,    80,    80,    80,    81,    80,
      82,    80,    83,    80,    80,    80,    80,    84,    84,    86,
      85,    85,    87,    87,    88,    88,    89,    89,    89,    89,
      89,    89,    89,    89,    90,    90,    91,    91,    92,    92,
      92,    92,    92,    92,    92,    92,    93,    93,    93,    93,
      93,    93,    93,    93,    93,    93,    93,    93,    94,    95,
      96,    96,    96,    96,    96,    97,    98,    98,    98,    98,
      98,    98,    98,    98,    98,    99,    99,   100,   100,   101,
     101,   102,   102,   103,   103,   103,   104,   104,   104,   104,
     104,   104,   104
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     4,     1,     2,     2,     1,     1,     0,
      10,     4,     2,     0,     3,     2,     2,     2,     3,     2,
       5,     5,     2,     3,     6,    10,     7,     9,     0,    13,
       0,     8,     0,     4,     2,     2,     1,     3,     1,     0,
       5,     4,     1,     1,     3,     4,     1,     3,     3,     5,
       2,     4,     6,     8,     3,     1,     3,     4,     1,     1,
       1,     1,     1,     1,     1,     2,     4,     4,     2,     3,
       3,     3,     3,     3,     3,     3,     1,     1,     0,     0,
       1,     1,     1,     1,     1,     3,     3,     3,     3,     3,
       3,     3,     4,     1,     1,     5,     4,     3,     1,     3,
       4,     1,     1,     1,     1,     0,     1,     2,     1,     2,
       3,     3,     2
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
  case 2: /* $@1: %empty  */
#line 441 "parser.y"
    { top=create_env(top,0); }
#line 1787 "parser.tab.c"
    break;

  case 3: /* S: $@1 PROGRAM M MEOF  */
#line 442 "parser.y"
    {
        if(e){ printf("%s\nRejected\n%s\nCould not generate TAC\n",buffer,err); e=0; }
        else {
            backpatch((yyvsp[-2].b)->N,(yyvsp[-1].addr));
            printf("%s\nAccepted -> Three Address Code:\n",buffer);
            /* run 3 optimisation passes */
            for(int p=0;p<4;p++){
                constantFolding();
                algebraicSimplification();
            }
            eliminateDeadCode();
            for(int i=0;i<code;i++) printf("%s",imcode[i]);
            print_all_envs();
        }
        YYACCEPT;
    }
#line 1808 "parser.tab.c"
    break;

  case 4: /* S: MEOF  */
#line 458 "parser.y"
         { YYACCEPT; }
#line 1814 "parser.tab.c"
    break;

  case 5: /* S: error MEOF  */
#line 459 "parser.y"
               { e=1; strcpy(err,"Invalid Statements");
        printf("%s\nRejected -> %s\n",buffer,err); YYACCEPT; }
#line 1821 "parser.tab.c"
    break;

  case 6: /* PROGRAM: FUNDECL PROGRAM  */
#line 463 "parser.y"
                         { if(!e){ (yyval.b)=createBoolNode(); (yyval.b)->N=merge((yyvsp[-1].b)->N,(yyvsp[0].b)->N); } }
#line 1827 "parser.tab.c"
    break;

  case 7: /* PROGRAM: STMNTS  */
#line 464 "parser.y"
                          { (yyval.b)=(yyvsp[0].b); }
#line 1833 "parser.tab.c"
    break;

  case 8: /* PROGRAM: FUNDECL  */
#line 465 "parser.y"
                          { if(!e){ (yyval.b)=createBoolNode(); (yyval.b)->N=(yyvsp[0].b)->N; } }
#line 1839 "parser.tab.c"
    break;

  case 9: /* $@2: %empty  */
#line 473 "parser.y"
    {
        if(!e){
            Function *f=createFunction((yyvsp[-3].str),(yyvsp[-4].type)->str);
            f->start_label=code;
            /* build param list */
            struct Decl *p=(yyvsp[-1].decl); int pc=0;
            while(p){ Param *pm=malloc(sizeof(Param)); strcpy(pm->name,p->key); strcpy(pm->type,p->type);
                pm->next=NULL; if(!f->params) f->params=pm; else{ Param *t=f->params; while(t->next) t=t->next; t->next=pm; }
                pc++; p=p->next; }
            f->param_count=pc;
            if(findFunction((yyvsp[-3].str))){ e=1; sprintf(err+strlen(err),"Redeclaration of function %s\n",(yyvsp[-3].str)); }
            else addFunction(f);
            sprintf(imcode[code],"%d BeginFunc %s %d\n",code,(yyvsp[-3].str),pc); code++;
            top=create_env(top,offset); offset=0;
            p=(yyvsp[-1].decl);
            while(p){
                Symbol *s=createSymbol(p->key); strcpy(s->type,p->type); s->offset=offset;
                if(!strcmp(p->type,"char")) offset+=1;
                else if(!strcmp(p->type,"short")) offset+=2;
                else if(!strcmp(p->type,"int")||!strcmp(p->type,"float")) offset+=4;
                else offset+=8;
                put(top->table,p->key,s);
                sprintf(imcode[code],"%d PopParam %s\n",code,p->key); code++;
                p=p->next;
            }
        }
    }
#line 1871 "parser.tab.c"
    break;

  case 10: /* FUNDECL: FUNCTION TYPE IDEN '(' PARAMLIST ')' $@2 '{' STMNTS '}'  */
#line 501 "parser.y"
    {
        if(!e){
            sprintf(imcode[code],"%d EndFunc %s\n",code,(yyvsp[-7].str)); code++;
            (yyval.b)=createBoolNode(); (yyval.b)->N=(yyvsp[-1].b)->N;
            top=top->prev;
            offset=top?top->prev_offset:0;
        }
    }
#line 1884 "parser.tab.c"
    break;

  case 11: /* PARAMLIST: TYPE IDEN ',' PARAMLIST  */
#line 512 "parser.y"
                              { if(!e){ (yyval.decl)=createDecl((yyvsp[-2].str)); char ct[100]; strcpy(ct,(yyvsp[-3].type)->str);
            if(ct[0]=='@') memmove(ct,ct+1,strlen(ct)); strcpy((yyval.decl)->type,ct); (yyval.decl)->next=(yyvsp[0].decl); } }
#line 1891 "parser.tab.c"
    break;

  case 12: /* PARAMLIST: TYPE IDEN  */
#line 514 "parser.y"
                              { if(!e){ (yyval.decl)=createDecl((yyvsp[0].str)); char ct[100]; strcpy(ct,(yyvsp[-1].type)->str);
            if(ct[0]=='@') memmove(ct,ct+1,strlen(ct)); strcpy((yyval.decl)->type,ct); } }
#line 1898 "parser.tab.c"
    break;

  case 13: /* PARAMLIST: %empty  */
#line 516 "parser.y"
                              { (yyval.decl)=NULL; }
#line 1904 "parser.tab.c"
    break;

  case 14: /* STMNTS: STMNTS M A  */
#line 522 "parser.y"
                   { if(!e){ backpatch((yyvsp[-2].b)->N,(yyvsp[-1].addr)); (yyval.b)=createBoolNode(); (yyval.b)->N=(yyvsp[0].b)->N;
                      (yyval.b)->B=merge((yyvsp[-2].b)->B,(yyvsp[0].b)->B); (yyval.b)->C=merge((yyvsp[-2].b)->C,(yyvsp[0].b)->C); } }
#line 1911 "parser.tab.c"
    break;

  case 15: /* STMNTS: A M  */
#line 524 "parser.y"
                   { if(!e){ (yyval.b)=createBoolNode(); (yyval.b)->N=(yyvsp[-1].b)->N; (yyval.b)->B=(yyvsp[-1].b)->B; (yyval.b)->C=(yyvsp[-1].b)->C; } }
#line 1917 "parser.tab.c"
    break;

  case 16: /* A: BREAK '$'  */
#line 529 "parser.y"
               { if(!e){ (yyval.b)=createBoolNode(); (yyval.b)->B=createNode(code);
                  sprintf(imcode[code],"%d goto ",code); code++; } }
#line 1924 "parser.tab.c"
    break;

  case 17: /* A: CONTINUE '$'  */
#line 531 "parser.y"
               { if(!e){ (yyval.b)=createBoolNode(); (yyval.b)->C=createNode(code);
                  sprintf(imcode[code],"%d goto ",code); code++; } }
#line 1931 "parser.tab.c"
    break;

  case 18: /* A: RETURN EXPR '$'  */
#line 534 "parser.y"
                  { if(!e){ sprintf(imcode[code],"%d Return %s\n",code,(yyvsp[-1].expr)->str); code++; (yyval.b)=createBoolNode(); } }
#line 1937 "parser.tab.c"
    break;

  case 19: /* A: RETURN '$'  */
#line 535 "parser.y"
                  { if(!e){ sprintf(imcode[code],"%d Return\n",code); code++; (yyval.b)=createBoolNode(); } }
#line 1943 "parser.tab.c"
    break;

  case 20: /* A: PRINT '(' EXPR ')' '$'  */
#line 537 "parser.y"
                         {
    if(!e){
        char *bt=getBaseType((yyvsp[-2].expr)->type);
        if(strstr((yyvsp[-2].expr)->type,"char[")) sprintf(imcode[code],"%d printstring %s\n",code,(yyvsp[-2].expr)->str);
        else if(!strcmp(bt,"char"))  sprintf(imcode[code],"%d printchar %s\n",code,(yyvsp[-2].expr)->str);
        else if(isFloatingType(bt))  sprintf(imcode[code],"%d printfloat %s\n",code,(yyvsp[-2].expr)->str);
        else                         sprintf(imcode[code],"%d printint %s\n",code,(yyvsp[-2].expr)->str);
        code++; (yyval.b)=createBoolNode();
    }
  }
#line 1958 "parser.tab.c"
    break;

  case 21: /* A: INPUT '(' EXPR ')' '$'  */
#line 547 "parser.y"
                         {
    if(!e){
        char *bt=getBaseType((yyvsp[-2].expr)->type);
        if(strstr((yyvsp[-2].expr)->type,"char[")) sprintf(imcode[code],"%d inputstring %s\n",code,(yyvsp[-2].expr)->str);
        else if(!strcmp(bt,"char"))  sprintf(imcode[code],"%d inputchar %s\n",code,(yyvsp[-2].expr)->str);
        else if(isFloatingType(bt))  sprintf(imcode[code],"%d inputfloat %s\n",code,(yyvsp[-2].expr)->str);
        else                         sprintf(imcode[code],"%d inputint %s\n",code,(yyvsp[-2].expr)->str);
        code++; (yyval.b)=createBoolNode();
    }
  }
#line 1973 "parser.tab.c"
    break;

  case 22: /* A: ASNEXPR '$'  */
#line 558 "parser.y"
              { if(!e){ (yyval.b)=(yyvsp[-1].b); } }
#line 1979 "parser.tab.c"
    break;

  case 23: /* A: ASNEXPR error MEOF  */
#line 559 "parser.y"
                     { strcat(err,"$ missing\n"); yyerrok; e=1;
        printf("%s\nRejected -> %s\n",buffer,err); YYACCEPT; }
#line 1986 "parser.tab.c"
    break;

  case 24: /* A: IF '(' BOOLEXPR ')' M A  */
#line 562 "parser.y"
                          {
    if(!e){ backpatch((yyvsp[-3].b)->T,(yyvsp[-1].addr)); (yyval.b)=createBoolNode();
        (yyval.b)->N=merge((yyvsp[-3].b)->F,(yyvsp[0].b)->N); (yyval.b)->B=(yyvsp[0].b)->B; (yyval.b)->C=(yyvsp[0].b)->C; } }
#line 1994 "parser.tab.c"
    break;

  case 25: /* A: IF '(' BOOLEXPR ')' M A ELSE NN M A  */
#line 565 "parser.y"
                                      {
    if(!e){ backpatch((yyvsp[-7].b)->T,(yyvsp[-5].addr)); backpatch((yyvsp[-7].b)->F,(yyvsp[-1].addr)); (yyval.b)=createBoolNode();
        (yyval.b)->N=merge(merge((yyvsp[-4].b)->N,(yyvsp[-2].b)->N),(yyvsp[0].b)->N);
        (yyval.b)->B=merge((yyvsp[-4].b)->B,(yyvsp[0].b)->B); (yyval.b)->C=merge((yyvsp[-4].b)->C,(yyvsp[0].b)->C); } }
#line 2003 "parser.tab.c"
    break;

  case 26: /* A: WHILE M '(' BOOLEXPR ')' M A  */
#line 570 "parser.y"
                               {
    if(!e){ backpatch((yyvsp[0].b)->N,(yyvsp[-5].addr)); backpatch((yyvsp[0].b)->C,(yyvsp[-5].addr)); backpatch((yyvsp[-3].b)->T,(yyvsp[-1].addr));
        sprintf(imcode[code],"%d goto %d\n",code,(yyvsp[-5].addr)); code++;
        backpatch((yyvsp[0].b)->B,code); (yyval.b)=createBoolNode(); (yyval.b)->N=(yyvsp[-3].b)->F; } }
#line 2012 "parser.tab.c"
    break;

  case 27: /* A: DO M A WHILE M '(' BOOLEXPR ')' '$'  */
#line 575 "parser.y"
                                      {
    if(!e){ backpatch((yyvsp[-6].b)->N,(yyvsp[-4].addr)); backpatch((yyvsp[-6].b)->C,(yyvsp[-4].addr)); backpatch((yyvsp[-2].b)->T,(yyvsp[-7].addr));
        backpatch((yyvsp[-6].b)->B,code); backpatch((yyvsp[-2].b)->F,code);
        (yyval.b)=createBoolNode(); (yyval.b)->N=NULL; } }
#line 2021 "parser.tab.c"
    break;

  case 28: /* $@3: %empty  */
#line 581 "parser.y"
    { sprintf(imcode[code],"%d goto %d\n",code,(yyvsp[-4].addr)); code++; }
#line 2027 "parser.tab.c"
    break;

  case 29: /* A: FOR '(' ASNEXPR '$' M BOOLEXPR '$' M ASNEXPR $@3 ')' M A  */
#line 582 "parser.y"
          {
    if(!e){ backpatch((yyvsp[-7].b)->T,(yyvsp[-1].addr)); backpatch((yyvsp[0].b)->N,(yyvsp[-5].addr)); backpatch((yyvsp[0].b)->C,(yyvsp[-5].addr));
        sprintf(imcode[code],"%d goto %d\n",code,(yyvsp[-5].addr)); code++;
        backpatch((yyvsp[0].b)->B,code); (yyval.b)=createBoolNode(); (yyval.b)->N=(yyvsp[-7].b)->F; } }
#line 2036 "parser.tab.c"
    break;

  case 30: /* $@4: %empty  */
#line 587 "parser.y"
                          { if(!e){ saveoffset=offset; strcpy(/* current_switch_var */ err+0,(yyvsp[-2].expr)->str); /* store switch expr */ } }
#line 2042 "parser.tab.c"
    break;

  case 31: /* A: SWITCH '(' EXPR ')' '{' $@4 CASE_LIST '}'  */
#line 590 "parser.y"
  {
    if(!e){ (yyval.b)=createBoolNode(); backpatch((yyvsp[-1].b)->N,code); backpatch((yyvsp[-1].b)->B,code); offset=saveoffset; }
  }
#line 2050 "parser.tab.c"
    break;

  case 32: /* $@5: %empty  */
#line 594 "parser.y"
      { top=create_env(top,offset); offset=0; }
#line 2056 "parser.tab.c"
    break;

  case 33: /* A: '{' $@5 STMNTS '}'  */
#line 594 "parser.y"
                                                           {
    if(!e){ (yyval.b)=createBoolNode(); (yyval.b)->N=(yyvsp[-1].b)->N; (yyval.b)->B=(yyvsp[-1].b)->B; (yyval.b)->C=(yyvsp[-1].b)->C;
        top=top->prev; offset=top?top->prev_offset:0; } }
#line 2064 "parser.tab.c"
    break;

  case 34: /* A: '{' '}'  */
#line 597 "parser.y"
          { if(!e){ (yyval.b)=createBoolNode(); } }
#line 2070 "parser.tab.c"
    break;

  case 35: /* A: EXPR '$'  */
#line 599 "parser.y"
                  { if(!e){ (yyval.b)=createBoolNode(); } }
#line 2076 "parser.tab.c"
    break;

  case 36: /* A: DECLSTATEMENT  */
#line 600 "parser.y"
                  { if(!e){ (yyval.b)=createBoolNode(); } }
#line 2082 "parser.tab.c"
    break;

  case 37: /* CASE_LIST: CASE_ITEM M CASE_LIST  */
#line 604 "parser.y"
                                 {
    if(!e){ backpatch((yyvsp[-2].b)->N,(yyvsp[-1].addr)); (yyval.b)=createBoolNode(); (yyval.b)->N=(yyvsp[0].b)->N; (yyval.b)->B=merge((yyvsp[-2].b)->B,(yyvsp[0].b)->B); } }
#line 2089 "parser.tab.c"
    break;

  case 38: /* CASE_LIST: CASE_ITEM  */
#line 606 "parser.y"
              { if(!e){ (yyval.b)=(yyvsp[0].b); } }
#line 2095 "parser.tab.c"
    break;

  case 39: /* @6: %empty  */
#line 611 "parser.y"
  {
    if(!e){
        /* current_switch_var is first bytes of err buffer – small trick */
        sprintf(imcode[code],"%d if %s != %s goto ",code,err,(yyvsp[-1].expr)->str);
        (yyval.addr)=code; code++;
    }
  }
#line 2107 "parser.tab.c"
    break;

  case 40: /* CASE_ITEM: CASE CASE_EXPR ':' @6 STMNTS  */
#line 618 "parser.y"
         {
    if(!e){ (yyval.b)=createBoolNode(); (yyval.b)->N=createNode((yyvsp[-1].addr)); (yyval.b)->B=(yyvsp[0].b)->B; }
  }
#line 2115 "parser.tab.c"
    break;

  case 41: /* CASE_ITEM: DEFAULT ':' M STMNTS  */
#line 621 "parser.y"
                         { if(!e){ (yyval.b)=createBoolNode(); (yyval.b)->N=NULL; (yyval.b)->B=(yyvsp[0].b)->B; } }
#line 2121 "parser.tab.c"
    break;

  case 42: /* CASE_EXPR: NUM  */
#line 624 "parser.y"
                { if(!e){ (yyval.expr)=createExpr(); strcpy((yyval.expr)->str,(yyvsp[0].str));
                   strcpy((yyval.expr)->type,checkfloat((yyvsp[0].str))?"float":"int"); } }
#line 2128 "parser.tab.c"
    break;

  case 43: /* CASE_EXPR: CHARR  */
#line 626 "parser.y"
                { if(!e){ (yyval.expr)=createExpr(); strcpy((yyval.expr)->str,(yyvsp[0].str)); strcpy((yyval.expr)->type,"char"); } }
#line 2134 "parser.tab.c"
    break;

  case 44: /* DECLSTATEMENT: TYPE DECLLIST '$'  */
#line 633 "parser.y"
                    {
    struct Decl *temp=(yyvsp[-1].decl);
    while(temp){
        char ct[100]; strcpy(ct,(yyvsp[-2].type)->str);
        if(ct[0]=='@') memmove(ct,ct+1,strlen(ct));

        if(temp->re){ e=1;
            Symbol *s=get(top->table,temp->key);
            sprintf(err+strlen(err),"Redeclaration of %s\n",s?s->name:temp->key); }

        if(!strcmp(temp->type,"")){          /* scalar */
            Symbol *s=get(top->table,temp->key);
            s->offset=offset; offset+=(yyvsp[-2].type)->size; strcpy(s->type,ct); s->dim_count=0;
        } else {                              /* array */
            Symbol *s=get(top->table,temp->key);
            s->offset=offset; offset+=temp->size*(yyvsp[-2].type)->size;
            /* build type string and dimensions */
            char dim_str[1000]; strcpy(dim_str,temp->type);
            char *tok=strtok(dim_str," ");
            if(tok&&!strcmp(tok,"array")) tok=strtok(NULL," ");
            int dims[10]; s->dim_count=0;
            while(tok&&s->dim_count<10){
                int d=atoi(tok); if(d>0){ dims[s->dim_count]=d; s->dimensions[s->dim_count]=d; s->dim_count++; }
                tok=strtok(NULL," ");
            }
            strcpy(s->type,ct);
            for(int i=0;i<s->dim_count;i++){ char dp[20]; sprintf(dp,"[%d]",dims[i]); strcat(s->type,dp); }
        }

        /* initialisation */
        if(!strcmp(temp->lt,"u")){
            /* no init */
        } else if(!strcmp(temp->lt,"array_init")){
            Symbol *s=get(top->table,temp->key);
            char ic[1000]; strcpy(ic,temp->op);
            char *tok2=strtok(ic,","); int idx=0;
            int es=4; char *bt=getBaseType(s->type);
            if(!strcmp(bt,"char")) es=1; else if(!strcmp(bt,"short")) es=2;
            else if(!strcmp(bt,"long")||!strcmp(bt,"double")) es=8;
            while(tok2){ sprintf(imcode[code],"%d %s[%d] = %s\n",code,temp->key,idx*es,tok2); code++;
                idx++; tok2=strtok(NULL,","); }
        } else if(!strcmp(ct,temp->lt)){
            sprintf(imcode[code],"%d %s = %s\n",code,temp->key,temp->op); code++;
        } else {
            /* type mismatch – cast */
            char *at=ct;
            if(temp->is_literal&&isNumericConstant(temp->op)){
                double v=atof(temp->op);
                if(!strcmp(at,"int")||!strcmp(at,"short")||!strcmp(at,"long")||!strcmp(at,"char"))
                    sprintf(imcode[code],"%d %s = %d\n",code,temp->key,(int)v);
                else sprintf(imcode[code],"%d %s = %g\n",code,temp->key,v);
            } else {
                sprintf(imcode[code],"%d %s = (%s) %s\n",code,temp->key,at,temp->op);
            }
            code++;
        }
        temp=temp->next;
    }
  }
#line 2198 "parser.tab.c"
    break;

  case 45: /* DECLSTATEMENT: TYPE DECLLIST error MEOF  */
#line 692 "parser.y"
                           { strcat(err,"$ missing\n"); yyerrok; e=1;
        printf("%s\nRejected -> %s\n",buffer,err); YYACCEPT; }
#line 2205 "parser.tab.c"
    break;

  case 46: /* DECLLIST: IDEN  */
#line 697 "parser.y"
       {
    if(!get(top->table,(yyvsp[0].str))){ Symbol *s=createSymbol((yyvsp[0].str)); put(top->table,(yyvsp[0].str),s); }
    else{ /* re-decl flag */ }
    (yyval.decl)=createDecl((yyvsp[0].str)); strcpy((yyval.decl)->lt,"u");
    (yyval.decl)->re=(get(top->table,(yyvsp[0].str))&&strlen(get(top->table,(yyvsp[0].str))->type)>0)?0:0; /* simplified */ }
#line 2215 "parser.tab.c"
    break;

  case 47: /* DECLLIST: IDEN ',' DECLLIST  */
#line 702 "parser.y"
                    {
    if(!get(top->table,(yyvsp[-2].str))){ Symbol *s=createSymbol((yyvsp[-2].str)); put(top->table,(yyvsp[-2].str),s); }
    (yyval.decl)=createDecl((yyvsp[-2].str)); strcpy((yyval.decl)->lt,"u"); (yyval.decl)->next=(yyvsp[0].decl); }
#line 2223 "parser.tab.c"
    break;

  case 48: /* DECLLIST: IDEN '=' EXPR  */
#line 705 "parser.y"
                {
    if(!get(top->table,(yyvsp[-2].str))){ Symbol *s=createSymbol((yyvsp[-2].str)); put(top->table,(yyvsp[-2].str),s); }
    (yyval.decl)=createDecl((yyvsp[-2].str)); strcpy((yyval.decl)->lt,(yyvsp[0].expr)->type); strcpy((yyval.decl)->op,(yyvsp[0].expr)->str);
    (yyval.decl)->is_literal=isLiteral((yyvsp[0].expr)->str); }
#line 2232 "parser.tab.c"
    break;

  case 49: /* DECLLIST: IDEN '=' EXPR ',' DECLLIST  */
#line 709 "parser.y"
                             {
    if(!get(top->table,(yyvsp[-4].str))){ Symbol *s=createSymbol((yyvsp[-4].str)); put(top->table,(yyvsp[-4].str),s); }
    (yyval.decl)=createDecl((yyvsp[-4].str)); strcpy((yyval.decl)->lt,(yyvsp[-2].expr)->type); strcpy((yyval.decl)->op,(yyvsp[-2].expr)->str);
    (yyval.decl)->is_literal=isLiteral((yyvsp[-2].expr)->str); (yyval.decl)->next=(yyvsp[0].decl); }
#line 2241 "parser.tab.c"
    break;

  case 50: /* DECLLIST: IDEN INDEX  */
#line 713 "parser.y"
             {
    if(!get(top->table,(yyvsp[-1].str))){ Symbol *s=createSymbol((yyvsp[-1].str)); put(top->table,(yyvsp[-1].str),s); }
    (yyval.decl)=createDecl((yyvsp[-1].str)); strcpy((yyval.decl)->type,(yyvsp[0].type)->str); (yyval.decl)->size=(yyvsp[0].type)->size; strcpy((yyval.decl)->lt,"u"); }
#line 2249 "parser.tab.c"
    break;

  case 51: /* DECLLIST: IDEN INDEX ',' DECLLIST  */
#line 716 "parser.y"
                          {
    if(!get(top->table,(yyvsp[-3].str))){ Symbol *s=createSymbol((yyvsp[-3].str)); put(top->table,(yyvsp[-3].str),s); }
    (yyval.decl)=createDecl((yyvsp[-3].str)); strcpy((yyval.decl)->type,(yyvsp[-2].type)->str); (yyval.decl)->size=(yyvsp[-2].type)->size; strcpy((yyval.decl)->lt,"u"); (yyval.decl)->next=(yyvsp[0].decl); }
#line 2257 "parser.tab.c"
    break;

  case 52: /* DECLLIST: IDEN INDEX '=' '{' INIT_LIST '}'  */
#line 719 "parser.y"
                                   {
    if(!get(top->table,(yyvsp[-5].str))){ Symbol *s=createSymbol((yyvsp[-5].str)); put(top->table,(yyvsp[-5].str),s); }
    (yyval.decl)=createDecl((yyvsp[-5].str)); strcpy((yyval.decl)->type,(yyvsp[-4].type)->str); (yyval.decl)->size=(yyvsp[-4].type)->size; strcpy((yyval.decl)->lt,"array_init");
    char is[1000]=""; struct Expr *ex=(yyvsp[-1].expr); int ix=0;
    while(ex){ if(ix) strcat(is,","); strcat(is,ex->str); ex=ex->next; ix++; } strcpy((yyval.decl)->op,is); }
#line 2267 "parser.tab.c"
    break;

  case 53: /* DECLLIST: IDEN INDEX '=' '{' INIT_LIST '}' ',' DECLLIST  */
#line 724 "parser.y"
                                                {
    if(!get(top->table,(yyvsp[-7].str))){ Symbol *s=createSymbol((yyvsp[-7].str)); put(top->table,(yyvsp[-7].str),s); }
    (yyval.decl)=createDecl((yyvsp[-7].str)); strcpy((yyval.decl)->type,(yyvsp[-6].type)->str); (yyval.decl)->size=(yyvsp[-6].type)->size; strcpy((yyval.decl)->lt,"array_init"); (yyval.decl)->next=(yyvsp[0].decl);
    char is[1000]=""; struct Expr *ex=(yyvsp[-3].expr); int ix=0;
    while(ex){ if(ix) strcat(is,","); strcat(is,ex->str); ex=ex->next; ix++; } strcpy((yyval.decl)->op,is); }
#line 2277 "parser.tab.c"
    break;

  case 54: /* INIT_LIST: EXPR ',' INIT_LIST  */
#line 731 "parser.y"
                              { if(!e){ (yyval.expr)=(yyvsp[-2].expr); (yyval.expr)->next=(yyvsp[0].expr); } }
#line 2283 "parser.tab.c"
    break;

  case 55: /* INIT_LIST: EXPR  */
#line 732 "parser.y"
                               { if(!e){ (yyval.expr)=(yyvsp[0].expr); (yyval.expr)->next=NULL; } }
#line 2289 "parser.tab.c"
    break;

  case 56: /* INDEX: '[' NUM ']'  */
#line 735 "parser.y"
                   {
    (yyval.type)=createType(); (yyval.type)->size=atoi((yyvsp[-1].str)); sprintf((yyval.type)->str,"array %d",atoi((yyvsp[-1].str)));
    if(checkfloat((yyvsp[-1].str))){ e=1; sprintf(err+strlen(err),"Array index cannot be float\n"); } }
#line 2297 "parser.tab.c"
    break;

  case 57: /* INDEX: '[' NUM ']' INDEX  */
#line 738 "parser.y"
                         {
    (yyval.type)=createType(); (yyval.type)->size=(yyvsp[0].type)->size*atoi((yyvsp[-2].str));
    sprintf((yyval.type)->str,"array %d %s",atoi((yyvsp[-2].str)),(yyvsp[0].type)->str);
    if(checkfloat((yyvsp[-2].str))){ e=1; sprintf(err+strlen(err),"Array index cannot be float\n"); } }
#line 2306 "parser.tab.c"
    break;

  case 58: /* TYPE: INT  */
#line 747 "parser.y"
             { (yyval.type)=createType(); strcpy((yyval.type)->str,(yyvsp[0].str)); (yyval.type)->size=4; }
#line 2312 "parser.tab.c"
    break;

  case 59: /* TYPE: FLOAT  */
#line 748 "parser.y"
             { (yyval.type)=createType(); strcpy((yyval.type)->str,(yyvsp[0].str)); (yyval.type)->size=4; }
#line 2318 "parser.tab.c"
    break;

  case 60: /* TYPE: CHAR  */
#line 749 "parser.y"
             { (yyval.type)=createType(); strcpy((yyval.type)->str,(yyvsp[0].str)); (yyval.type)->size=1; }
#line 2324 "parser.tab.c"
    break;

  case 61: /* TYPE: SHORT  */
#line 750 "parser.y"
             { (yyval.type)=createType(); strcpy((yyval.type)->str,(yyvsp[0].str)); (yyval.type)->size=2; }
#line 2330 "parser.tab.c"
    break;

  case 62: /* TYPE: LONG  */
#line 751 "parser.y"
             { (yyval.type)=createType(); strcpy((yyval.type)->str,(yyvsp[0].str)); (yyval.type)->size=8; }
#line 2336 "parser.tab.c"
    break;

  case 63: /* TYPE: DOUBLE  */
#line 752 "parser.y"
             { (yyval.type)=createType(); strcpy((yyval.type)->str,(yyvsp[0].str)); (yyval.type)->size=8; }
#line 2342 "parser.tab.c"
    break;

  case 64: /* TYPE: VOID  */
#line 753 "parser.y"
             { (yyval.type)=createType(); strcpy((yyval.type)->str,(yyvsp[0].str)); (yyval.type)->size=0; }
#line 2348 "parser.tab.c"
    break;

  case 65: /* TYPE: CONST TYPE  */
#line 754 "parser.y"
                 { (yyval.type)=(yyvsp[0].type); sprintf((yyval.type)->str,"const %s",(yyvsp[0].type)->str); }
#line 2354 "parser.tab.c"
    break;

  case 66: /* BOOLEXPR: BOOLEXPR OR M BOOLEXPR  */
#line 761 "parser.y"
                          { if(!e){ backpatch((yyvsp[-3].b)->F,(yyvsp[-1].addr)); (yyval.b)=createBoolNode(); (yyval.b)->T=merge((yyvsp[-3].b)->T,(yyvsp[0].b)->T); (yyval.b)->F=(yyvsp[0].b)->F; } }
#line 2360 "parser.tab.c"
    break;

  case 67: /* BOOLEXPR: BOOLEXPR AND M BOOLEXPR  */
#line 762 "parser.y"
                          { if(!e){ backpatch((yyvsp[-3].b)->T,(yyvsp[-1].addr)); (yyval.b)=createBoolNode(); (yyval.b)->T=(yyvsp[0].b)->T; (yyval.b)->F=merge((yyvsp[-3].b)->F,(yyvsp[0].b)->F); } }
#line 2366 "parser.tab.c"
    break;

  case 68: /* BOOLEXPR: '!' BOOLEXPR  */
#line 763 "parser.y"
               { if(!e){ (yyval.b)=createBoolNode(); (yyval.b)->T=(yyvsp[0].b)->F; (yyval.b)->F=(yyvsp[0].b)->T; } }
#line 2372 "parser.tab.c"
    break;

  case 69: /* BOOLEXPR: '(' BOOLEXPR ')'  */
#line 764 "parser.y"
                   { if(!e){ (yyval.b)=createBoolNode(); (yyval.b)->T=(yyvsp[-1].b)->T; (yyval.b)->F=(yyvsp[-1].b)->F; } }
#line 2378 "parser.tab.c"
    break;

  case 70: /* BOOLEXPR: EXPR LT EXPR  */
#line 765 "parser.y"
               { if(!e){ sprintf(imcode[code],"%d if %s %s %s goto ",code,(yyvsp[-2].expr)->str,(yyvsp[-1].str),(yyvsp[0].expr)->str);
    (yyval.b)=createBoolNode(); (yyval.b)->T=createNode(code); code++;
    sprintf(imcode[code],"%d goto ",code); (yyval.b)->F=createNode(code); code++; } }
#line 2386 "parser.tab.c"
    break;

  case 71: /* BOOLEXPR: EXPR GT EXPR  */
#line 768 "parser.y"
               { if(!e){ sprintf(imcode[code],"%d if %s %s %s goto ",code,(yyvsp[-2].expr)->str,(yyvsp[-1].str),(yyvsp[0].expr)->str);
    (yyval.b)=createBoolNode(); (yyval.b)->T=createNode(code); code++;
    sprintf(imcode[code],"%d goto ",code); (yyval.b)->F=createNode(code); code++; } }
#line 2394 "parser.tab.c"
    break;

  case 72: /* BOOLEXPR: EXPR EQ EXPR  */
#line 771 "parser.y"
               { if(!e){ sprintf(imcode[code],"%d if %s %s %s goto ",code,(yyvsp[-2].expr)->str,(yyvsp[-1].str),(yyvsp[0].expr)->str);
    (yyval.b)=createBoolNode(); (yyval.b)->T=createNode(code); code++;
    sprintf(imcode[code],"%d goto ",code); (yyval.b)->F=createNode(code); code++; } }
#line 2402 "parser.tab.c"
    break;

  case 73: /* BOOLEXPR: EXPR NE EXPR  */
#line 774 "parser.y"
               { if(!e){ sprintf(imcode[code],"%d if %s %s %s goto ",code,(yyvsp[-2].expr)->str,(yyvsp[-1].str),(yyvsp[0].expr)->str);
    (yyval.b)=createBoolNode(); (yyval.b)->T=createNode(code); code++;
    sprintf(imcode[code],"%d goto ",code); (yyval.b)->F=createNode(code); code++; } }
#line 2410 "parser.tab.c"
    break;

  case 74: /* BOOLEXPR: EXPR LE EXPR  */
#line 777 "parser.y"
               { if(!e){ sprintf(imcode[code],"%d if %s %s %s goto ",code,(yyvsp[-2].expr)->str,(yyvsp[-1].str),(yyvsp[0].expr)->str);
    (yyval.b)=createBoolNode(); (yyval.b)->T=createNode(code); code++;
    sprintf(imcode[code],"%d goto ",code); (yyval.b)->F=createNode(code); code++; } }
#line 2418 "parser.tab.c"
    break;

  case 75: /* BOOLEXPR: EXPR GE EXPR  */
#line 780 "parser.y"
               { if(!e){ sprintf(imcode[code],"%d if %s %s %s goto ",code,(yyvsp[-2].expr)->str,(yyvsp[-1].str),(yyvsp[0].expr)->str);
    (yyval.b)=createBoolNode(); (yyval.b)->T=createNode(code); code++;
    sprintf(imcode[code],"%d goto ",code); (yyval.b)->F=createNode(code); code++; } }
#line 2426 "parser.tab.c"
    break;

  case 76: /* BOOLEXPR: TR  */
#line 783 "parser.y"
     { if(!e){ (yyval.b)=createBoolNode(); (yyval.b)->T=createNode(code);
    sprintf(imcode[code],"%d goto ",code); code++; } }
#line 2433 "parser.tab.c"
    break;

  case 77: /* BOOLEXPR: FL  */
#line 785 "parser.y"
     { if(!e){ (yyval.b)=createBoolNode(); (yyval.b)->F=createNode(code);
    sprintf(imcode[code],"%d goto ",code); code++; } }
#line 2440 "parser.tab.c"
    break;

  case 78: /* M: %empty  */
#line 789 "parser.y"
    { (yyval.addr)=code; }
#line 2446 "parser.tab.c"
    break;

  case 79: /* NN: %empty  */
#line 790 "parser.y"
    { (yyval.b)=createBoolNode(); (yyval.b)->N=createNode(code);
      sprintf(imcode[code],"%d goto ",code); code++; }
#line 2453 "parser.tab.c"
    break;

  case 80: /* ASSGN: '='  */
#line 796 "parser.y"
             { strcpy((yyval.str),"="); }
#line 2459 "parser.tab.c"
    break;

  case 81: /* ASSGN: PASN  */
#line 797 "parser.y"
             { strcpy((yyval.str),(yyvsp[0].str)); }
#line 2465 "parser.tab.c"
    break;

  case 82: /* ASSGN: MASN  */
#line 798 "parser.y"
             { strcpy((yyval.str),(yyvsp[0].str)); }
#line 2471 "parser.tab.c"
    break;

  case 83: /* ASSGN: DASN  */
#line 799 "parser.y"
             { strcpy((yyval.str),(yyvsp[0].str)); }
#line 2477 "parser.tab.c"
    break;

  case 84: /* ASSGN: SASN  */
#line 800 "parser.y"
             { strcpy((yyval.str),(yyvsp[0].str)); }
#line 2483 "parser.tab.c"
    break;

  case 85: /* ASNEXPR: EXPR ASSGN EXPR  */
#line 804 "parser.y"
                  {
    if(!e&&(yyvsp[-2].expr)->lv){
        if(strlen((yyvsp[-1].str))==1){
            sprintf(imcode[code],"%d %s = %s\n",code,(yyvsp[-2].expr)->str,(yyvsp[0].expr)->str); code++;
        } else {
            char *t=genvar();
            sprintf(imcode[code],"%d %s = %s %c %s\n",code,t,(yyvsp[-2].expr)->str,(yyvsp[-1].str)[0],(yyvsp[0].expr)->str); code++;
            sprintf(imcode[code],"%d %s = %s\n",code,(yyvsp[-2].expr)->str,t); code++;
        }
        (yyval.b)=createBoolNode();
    }
    if(!(yyvsp[-2].expr)->lv){ e=1; strcat(err,"L value not assignable\n"); }
  }
#line 2501 "parser.tab.c"
    break;

  case 86: /* EXPR: EXPR '+' EXPR  */
#line 823 "parser.y"
                {
    if(!e){ (yyval.expr)=createExpr();
        char ct1[100]="",ct2[100]=""; checkType((yyvsp[-2].expr),(yyvsp[0].expr),ct1,ct2,(yyval.expr)->type);
        if(strlen(ct1)) strcpy((yyvsp[-2].expr)->str,ct1); if(strlen(ct2)) strcpy((yyvsp[0].expr)->str,ct2);
        char *t=genvar(); strcpy((yyval.expr)->str,t);
        sprintf(imcode[code],"%d %s = %s + %s\n",code,t,(yyvsp[-2].expr)->str,(yyvsp[0].expr)->str); code++; (yyval.expr)->lv=0; } }
#line 2512 "parser.tab.c"
    break;

  case 87: /* EXPR: EXPR '-' EXPR  */
#line 829 "parser.y"
                {
    if(!e){ (yyval.expr)=createExpr();
        char ct1[100]="",ct2[100]=""; checkType((yyvsp[-2].expr),(yyvsp[0].expr),ct1,ct2,(yyval.expr)->type);
        if(strlen(ct1)) strcpy((yyvsp[-2].expr)->str,ct1); if(strlen(ct2)) strcpy((yyvsp[0].expr)->str,ct2);
        char *t=genvar(); strcpy((yyval.expr)->str,t);
        sprintf(imcode[code],"%d %s = %s - %s\n",code,t,(yyvsp[-2].expr)->str,(yyvsp[0].expr)->str); code++; (yyval.expr)->lv=0; } }
#line 2523 "parser.tab.c"
    break;

  case 88: /* EXPR: EXPR '*' EXPR  */
#line 835 "parser.y"
                {
    if(!e){ (yyval.expr)=createExpr();
        char ct1[100]="",ct2[100]=""; checkType((yyvsp[-2].expr),(yyvsp[0].expr),ct1,ct2,(yyval.expr)->type);
        if(strlen(ct1)) strcpy((yyvsp[-2].expr)->str,ct1); if(strlen(ct2)) strcpy((yyvsp[0].expr)->str,ct2);
        char *t=genvar(); strcpy((yyval.expr)->str,t);
        sprintf(imcode[code],"%d %s = %s * %s\n",code,t,(yyvsp[-2].expr)->str,(yyvsp[0].expr)->str); code++; (yyval.expr)->lv=0; } }
#line 2534 "parser.tab.c"
    break;

  case 89: /* EXPR: EXPR '/' EXPR  */
#line 841 "parser.y"
                {
    if(!e){ (yyval.expr)=createExpr();
        char ct1[100]="",ct2[100]=""; checkType((yyvsp[-2].expr),(yyvsp[0].expr),ct1,ct2,(yyval.expr)->type);
        if(strlen(ct1)) strcpy((yyvsp[-2].expr)->str,ct1); if(strlen(ct2)) strcpy((yyvsp[0].expr)->str,ct2);
        char *t=genvar(); strcpy((yyval.expr)->str,t);
        sprintf(imcode[code],"%d %s = %s / %s\n",code,t,(yyvsp[-2].expr)->str,(yyvsp[0].expr)->str); code++; (yyval.expr)->lv=0; } }
#line 2545 "parser.tab.c"
    break;

  case 90: /* EXPR: EXPR '%' EXPR  */
#line 847 "parser.y"
                {
    if(!e){ (yyval.expr)=createExpr();
        if(isFloatingType((yyvsp[-2].expr)->type)||isFloatingType((yyvsp[0].expr)->type)){ e=1; sprintf(err+strlen(err),"invalid %% on float\n"); }
        char ct1[100]="",ct2[100]=""; checkType((yyvsp[-2].expr),(yyvsp[0].expr),ct1,ct2,(yyval.expr)->type);
        if(strlen(ct1)) strcpy((yyvsp[-2].expr)->str,ct1); if(strlen(ct2)) strcpy((yyvsp[0].expr)->str,ct2);
        char *t=genvar(); strcpy((yyval.expr)->str,t);
        sprintf(imcode[code],"%d %s = %s %% %s\n",code,t,(yyvsp[-2].expr)->str,(yyvsp[0].expr)->str); code++; (yyval.expr)->lv=0; } }
#line 2557 "parser.tab.c"
    break;

  case 91: /* EXPR: '(' EXPR ')'  */
#line 854 "parser.y"
               { if(!e){ (yyval.expr)=createExpr(); strcpy((yyval.expr)->str,(yyvsp[-1].expr)->str); strcpy((yyval.expr)->type,(yyvsp[-1].expr)->type); (yyval.expr)->lv=(yyvsp[-1].expr)->lv; } }
#line 2563 "parser.tab.c"
    break;

  case 92: /* EXPR: '(' TYPE ')' EXPR  */
#line 855 "parser.y"
                    {
    if(!e){ (yyval.expr)=createExpr(); char ct[100]; strcpy(ct,(yyvsp[-2].type)->str);
        if(ct[0]=='@') memmove(ct,ct+1,strlen(ct));
        if(isNumericConstant((yyvsp[0].expr)->str)){
            double v=atof((yyvsp[0].expr)->str);
            if(!strcmp(ct,"int")||!strcmp(ct,"char")||!strcmp(ct,"short")||!strcmp(ct,"long"))
                sprintf((yyval.expr)->str,"%d",(int)v);
            else sprintf((yyval.expr)->str,"%g",v);
        } else sprintf((yyval.expr)->str,"(%s)%s",ct,(yyvsp[0].expr)->str);
        strcpy((yyval.expr)->type,ct); (yyval.expr)->lv=0; } }
#line 2578 "parser.tab.c"
    break;

  case 93: /* EXPR: FUNCALL  */
#line 865 "parser.y"
          { (yyval.expr)=(yyvsp[0].expr); }
#line 2584 "parser.tab.c"
    break;

  case 94: /* EXPR: TERM  */
#line 866 "parser.y"
          { (yyval.expr)=(yyvsp[0].expr); }
#line 2590 "parser.tab.c"
    break;

  case 95: /* FUNCALL: CALL IDEN '(' ARGLIST ')'  */
#line 873 "parser.y"
                            {
    if(!e){
        Function *f=findFunction((yyvsp[-3].str));
        if(!f){ e=1; sprintf(err+strlen(err),"Function %s not declared\n",(yyvsp[-3].str)); (yyval.expr)=createExpr(); }
        else {
            int ac=0; struct Expr *a=(yyvsp[-1].expr); while(a){ ac++; a=a->next; }
            if(ac!=f->param_count){ e=1; sprintf(err+strlen(err),"Arg count mismatch for %s\n",(yyvsp[-3].str)); }
            /* push in reverse */
            struct Expr *rev=NULL; a=(yyvsp[-1].expr);
            while(a){ struct Expr *tmp=createExpr(); strcpy(tmp->str,a->str); strcpy(tmp->type,a->type);
                tmp->next=rev; rev=tmp; a=a->next; }
            a=rev; while(a){ sprintf(imcode[code],"%d PushParam %s\n",code,a->str); code++; a=a->next; }
            char *rv=genvar(); sprintf(imcode[code],"%d %s = Call %s\n",code,rv,(yyvsp[-3].str)); code++;
            (yyval.expr)=createExpr(); strcpy((yyval.expr)->str,rv); strcpy((yyval.expr)->type,f->return_type); (yyval.expr)->lv=0;
        }
    }
  }
#line 2612 "parser.tab.c"
    break;

  case 96: /* FUNCALL: CALL IDEN '(' ')'  */
#line 890 "parser.y"
                    {
    if(!e){
        Function *f=findFunction((yyvsp[-2].str));
        if(!f){ e=1; sprintf(err+strlen(err),"Function %s not declared\n",(yyvsp[-2].str)); (yyval.expr)=createExpr(); }
        else {
            if(f->param_count){ e=1; sprintf(err+strlen(err),"%s expects %d args, got 0\n",(yyvsp[-2].str),f->param_count); }
            char *rv=genvar(); sprintf(imcode[code],"%d %s = Call %s\n",code,rv,(yyvsp[-2].str)); code++;
            (yyval.expr)=createExpr(); strcpy((yyval.expr)->str,rv); strcpy((yyval.expr)->type,f->return_type); (yyval.expr)->lv=0;
        }
    }
  }
#line 2628 "parser.tab.c"
    break;

  case 97: /* ARGLIST: EXPR ',' ARGLIST  */
#line 903 "parser.y"
                          { if(!e){ (yyval.expr)=(yyvsp[-2].expr); (yyval.expr)->next=(yyvsp[0].expr); } }
#line 2634 "parser.tab.c"
    break;

  case 98: /* ARGLIST: EXPR  */
#line 904 "parser.y"
                           { if(!e){ (yyval.expr)=(yyvsp[0].expr); (yyval.expr)->next=NULL; } }
#line 2640 "parser.tab.c"
    break;

  case 99: /* SUBSCRIPTS: '[' EXPR ']'  */
#line 911 "parser.y"
               { if(!e){ (yyval.sub)=createSubscript(); sprintf((yyval.sub)->indices,"[%s]",(yyvsp[-1].expr)->str); (yyval.sub)->count=1; } }
#line 2646 "parser.tab.c"
    break;

  case 100: /* SUBSCRIPTS: SUBSCRIPTS '[' EXPR ']'  */
#line 912 "parser.y"
                          { if(!e){ (yyval.sub)=createSubscript();
    sprintf((yyval.sub)->indices,"%s[%s]",(yyvsp[-3].sub)->indices,(yyvsp[-1].expr)->str); (yyval.sub)->count=(yyvsp[-3].sub)->count+1; } }
#line 2653 "parser.tab.c"
    break;

  case 101: /* OPR: INC  */
#line 916 "parser.y"
         { strcpy((yyval.str),(yyvsp[0].str)); }
#line 2659 "parser.tab.c"
    break;

  case 102: /* OPR: DEC  */
#line 916 "parser.y"
                                  { strcpy((yyval.str),(yyvsp[0].str)); }
#line 2665 "parser.tab.c"
    break;

  case 103: /* UN: '-'  */
#line 917 "parser.y"
        { strcpy((yyval.str),"-"); }
#line 2671 "parser.tab.c"
    break;

  case 104: /* UN: '+'  */
#line 917 "parser.y"
                                  { strcpy((yyval.str),"+"); }
#line 2677 "parser.tab.c"
    break;

  case 105: /* UN: %empty  */
#line 917 "parser.y"
                                                        { strcpy((yyval.str),""); }
#line 2683 "parser.tab.c"
    break;

  case 106: /* TERM: STRING  */
#line 920 "parser.y"
         {
    (yyval.expr)=createExpr(); strcpy((yyval.expr)->str,(yyvsp[0].str)); strcpy((yyval.expr)->type,"char*");
    (yyval.expr)->str_len=strlen((yyvsp[0].str))-2+1; (yyval.expr)->lv=0; }
#line 2691 "parser.tab.c"
    break;

  case 107: /* TERM: UN NUM  */
#line 923 "parser.y"
         {
    (yyval.expr)=createExpr();
    if(!strcmp((yyvsp[-1].str),"-")){ char neg[100]; sprintf(neg,"-%s",(yyvsp[0].str)); strcpy((yyval.expr)->str,neg); }
    else strcpy((yyval.expr)->str,(yyvsp[0].str));
    strcpy((yyval.expr)->type,checkfloat((yyvsp[0].str))?"float":"int"); (yyval.expr)->lv=0; }
#line 2701 "parser.tab.c"
    break;

  case 108: /* TERM: CHARR  */
#line 928 "parser.y"
        {
    (yyval.expr)=createExpr(); strcpy((yyval.expr)->str,(yyvsp[0].str)); strcpy((yyval.expr)->type,"char"); (yyval.expr)->lv=0; }
#line 2708 "parser.tab.c"
    break;

  case 109: /* TERM: UN IDEN  */
#line 931 "parser.y"
          {
    (yyval.expr)=createExpr();
    Symbol *s=env_get(top,(yyvsp[0].str));
    if(!s){ e=1; sprintf(err+strlen(err),"%s not declared\n",(yyvsp[0].str)); strcpy((yyval.expr)->type,"int"); }
    else strcpy((yyval.expr)->type,s->type);
    if(!strcmp((yyvsp[-1].str),"-")){ char *t=genvar(); strcpy((yyval.expr)->str,t);
        sprintf(imcode[code],"%d %s = - %s\n",code,t,(yyvsp[0].str)); code++; (yyval.expr)->lv=0; }
    else { strcpy((yyval.expr)->str,(yyvsp[0].str)); (yyval.expr)->lv=1; } }
#line 2721 "parser.tab.c"
    break;

  case 110: /* TERM: UN IDEN SUBSCRIPTS  */
#line 940 "parser.y"
                     {
    (yyval.expr)=createExpr();
    Symbol *sym=env_get(top,(yyvsp[-1].str));
    if(!sym){ e=1; sprintf(err+strlen(err),"%s not declared\n",(yyvsp[-1].str)); strcpy((yyval.expr)->type,"int"); }
    else { char *bt=getBaseType(sym->type); strcpy((yyval.expr)->type,bt); }
    char *off=sym?calculateArrayOffset(sym,(yyvsp[0].sub),(yyvsp[-1].str)):(yyvsp[-1].str);
    if(!strcmp((yyvsp[-2].str),"-")){ char *t=genvar(); strcpy((yyval.expr)->str,t);
        sprintf(imcode[code],"%d %s = - %s[%s]\n",code,t,(yyvsp[-1].str),off); code++; (yyval.expr)->lv=0; }
    else { sprintf((yyval.expr)->str,"%s[%s]",(yyvsp[-1].str),off); (yyval.expr)->lv=1; } }
#line 2735 "parser.tab.c"
    break;

  case 111: /* TERM: UN OPR IDEN  */
#line 950 "parser.y"
              {
    (yyval.expr)=createExpr();
    Symbol *s=env_get(top,(yyvsp[0].str));
    if(!s){ e=1; sprintf(err+strlen(err),"%s not declared\n",(yyvsp[0].str)); }
    else strcpy((yyval.expr)->type,s->type);
    char *t=genvar();
    sprintf(imcode[code],"%d %s = %s %c 1\n",code,t,(yyvsp[0].str),(yyvsp[-1].str)[0]); code++;
    sprintf(imcode[code],"%d %s = %s\n",code,(yyvsp[0].str),t); code++;
    strcpy((yyval.expr)->str,t); (yyval.expr)->lv=0; }
#line 2749 "parser.tab.c"
    break;

  case 112: /* TERM: IDEN OPR  */
#line 960 "parser.y"
           {
    (yyval.expr)=createExpr();
    Symbol *s=env_get(top,(yyvsp[-1].str));
    if(!s){ e=1; sprintf(err+strlen(err),"%s not declared\n",(yyvsp[-1].str)); }
    else strcpy((yyval.expr)->type,s->type);
    char *saved=genvar(); char *t=genvar();
    sprintf(imcode[code],"%d %s = %s\n",code,saved,(yyvsp[-1].str)); code++;
    sprintf(imcode[code],"%d %s = %s %c 1\n",code,t,(yyvsp[-1].str),(yyvsp[0].str)[0]); code++;
    sprintf(imcode[code],"%d %s = %s\n",code,(yyvsp[-1].str),t); code++;
    strcpy((yyval.expr)->str,saved); (yyval.expr)->lv=0; }
#line 2764 "parser.tab.c"
    break;


#line 2768 "parser.tab.c"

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

#line 972 "parser.y"


/* ══════════════════════════════════════════════
   YYERROR / MAIN
   ══════════════════════════════════════════════ */
int yyerror(char *msg){ return 0; }

int main(int argc,char *argv[]){
    memset(imcode,0,sizeof(imcode));
    yyin=fopen(argv[1],"r");
    yyparse();
    return 0;
}
