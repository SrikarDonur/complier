%{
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

%}

/* ── Union: NO custom types, only primitives ────────────────── */
%union {
    char str[256];
    struct { char place[128]; char type[20]; } expr;
    struct { int ts; int tl; int fs; int fl; }  bval;   /* true/false list as (start,len) */
    int ival;
}

/* ── Tokens ─────────────────────────────────────────────────── */
%token <str> IDENTIFIER NUMBER CHARLIT STRING
%token IS SHOW LOOP REPEAT ITERATE WHEN OTHERWISE UNLESS UNTIL INPUT ASK
%token BEGIN_TOK END_TOK FUNC RET CALL CONST_TOK
%token INT_TYPE FLOAT_TYPE CHAR_TYPE DOUBLE_TYPE LONG_TYPE SHORT_TYPE VOID_TYPE BOOL_TYPE
%token PLUS MINUS MULT DIV MOD
%token PLUS_ASN MINUS_ASN MULT_ASN DIV_ASN MOD_ASN BAND_ASN BOR_ASN
%token INC DEC BAND BOR BXOR BNOT LSHIFT RSHIFT
%token AND OR NOT LT GT LE GE EQ NE
%token LPAREN RPAREN LBRACKET RBRACKET LBRACE RBRACE
%token COMMA DOLLAR COLON
%token SWITCH CASE_TOK DEFAULT_TOK BREAK_TOK CONTINUE_TOK SIZEOF

/* ── Non-terminal types ─────────────────────────────────────── */
%type <expr> EXPR TERM FACTOR
%type <str>  DTYPE FOR_STEP
%type <bval> BOOLEXPR IF_OPEN
%type <ival> MARKER

/* ── Precedence ─────────────────────────────────────────────── */
%right BAND_ASN BOR_ASN PLUS_ASN MINUS_ASN MULT_ASN DIV_ASN MOD_ASN
%left  OR
%left  AND
%left  BOR
%left  BXOR
%left  BAND
%left  EQ NE
%left  LT GT LE GE
%left  LSHIFT RSHIFT
%left  PLUS MINUS
%left  MULT DIV MOD
%right NOT BNOT UMINUS
%nonassoc INC DEC
%nonassoc LOWER_THAN_OTHERWISE
%nonassoc OTHERWISE

%%

PROGRAM  : STMTLIST ;
STMTLIST : STMTLIST STMT | STMT ;

STMT
    : DECL_STMT | ASSIGN_STMT | SHOW_STMT | ASK_STMT
    | IF_STMT | UNLESS_STMT | LOOP_STMT | UNTIL_STMT | DOWHILE_STMT | FOR_STMT | SWITCH_STMT
    | FUNC_DECL | RET_STMT | BREAK_STMT | CONTINUE_STMT | CALL_STMT
    | error DOLLAR { yyerrok; }
    ;

/* ── Types ── */
DTYPE
    : INT_TYPE    { strcpy($$,"int");    }
    | FLOAT_TYPE  { strcpy($$,"float");  }
    | CHAR_TYPE   { strcpy($$,"char");   }
    | DOUBLE_TYPE { strcpy($$,"double"); }
    | LONG_TYPE   { strcpy($$,"long");   }
    | SHORT_TYPE  { strcpy($$,"short");  }
    | VOID_TYPE   { strcpy($$,"void");   }
    | BOOL_TYPE   { strcpy($$,"bool");   }
    ;

/* ── Declarations ── */
DECL_STMT
    : DTYPE IDENTIFIER IS EXPR DOLLAR
        { sym_put($2,$1,0,0,0); emit("%s = %s",$2,$4.place); }
    | CONST_TOK DTYPE IDENTIFIER IS EXPR DOLLAR
        { sym_put($3,$2,0,0,1); emit("%s = %s",$3,$5.place); }
    | DTYPE IDENTIFIER DOLLAR
        { sym_put($2,$1,0,0,0); }
    | DTYPE IDENTIFIER LBRACKET NUMBER RBRACKET DOLLAR
        { sym_put($2,$1,1,atoi($4),0); emit("alloc %s[%s]",$2,$4); }
    | DTYPE IDENTIFIER LBRACKET NUMBER RBRACKET IS LBRACE INITLIST RBRACE DOLLAR
        { sym_put($2,$1,1,atoi($4),0); emit("alloc %s[%s]",$2,$4); }
    ;

INITLIST : INITLIST COMMA EXPR { emit("init_val %s",$3.place); }
         | EXPR                 { emit("init_val %s",$1.place); }
         ;

/* ── Assignment ── */
ASSIGN_STMT
    : IDENTIFIER IS EXPR DOLLAR
        { Entry *e=sym_get($1);
          if(!e){fprintf(stderr,"Err: '%s' undeclared line %d\n",$1,yylineno);error_flag=1;}
          else if(e->is_const){fprintf(stderr,"Err: '%s' is const line %d\n",$1,yylineno);error_flag=1;}
          emit("%s = %s",$1,$3.place); }
    | IDENTIFIER LBRACKET EXPR RBRACKET IS EXPR DOLLAR
        { if(!sym_get($1)){fprintf(stderr,"Err: '%s' undeclared line %d\n",$1,yylineno);error_flag=1;}
          emit("%s[%s] = %s",$1,$3.place,$6.place); }
    | IDENTIFIER PLUS_ASN  EXPR DOLLAR { emit("%s = %s + %s",$1,$1,$3.place); }
    | IDENTIFIER MINUS_ASN EXPR DOLLAR { emit("%s = %s - %s",$1,$1,$3.place); }
    | IDENTIFIER MULT_ASN  EXPR DOLLAR { emit("%s = %s * %s",$1,$1,$3.place); }
    | IDENTIFIER DIV_ASN   EXPR DOLLAR { emit("%s = %s / %s",$1,$1,$3.place); }
    | IDENTIFIER MOD_ASN   EXPR DOLLAR { emit("%s = %s %% %s",$1,$1,$3.place); }
    | IDENTIFIER BAND_ASN  EXPR DOLLAR { emit("%s = %s & %s",$1,$1,$3.place); }
    | IDENTIFIER BOR_ASN   EXPR DOLLAR { emit("%s = %s | %s",$1,$1,$3.place); }
    | IDENTIFIER INC DOLLAR { emit("%s = %s + 1",$1,$1); }
    | IDENTIFIER DEC DOLLAR { emit("%s = %s - 1",$1,$1); }
    ;

/* ── Show ── */
SHOW_STMT
    : SHOW LPAREN EXPR   RPAREN DOLLAR { emit("print %s",$3.place); }
    | SHOW LPAREN STRING RPAREN DOLLAR { emit("print %s",$3); }
    ;

/* ── Ask (input) ── */
ASK_STMT
    : ASK LPAREN IDENTIFIER RPAREN DOLLAR
        { Entry *e=sym_get($3);
          if(!e){fprintf(stderr,"Err: '%s' undeclared line %d\n",$3,yylineno);error_flag=1;}
          else emit("input %s",$3); }
    | ASK LPAREN IDENTIFIER RBRACKET DOLLAR
        { emit("input %s",$3); }
    ;

/* ── Unless (reverse if: runs block when condition is FALSE) ── */
UNLESS_STMT
    : UNLESS LPAREN BOOLEXPR RPAREN BEGIN_TOK
        { int fl=new_label();
          { BPList f; f.start=$3.fs; f.len=$3.fl; bp_patch(f,fl); }
          emit("L%d:",fl); }
      STMTLIST END_TOK
        { int end=new_label(), tl=new_label();
          emit("goto L%d",end);
          { BPList t; t.start=$3.ts; t.len=$3.tl; bp_patch(t,tl); }
          emit("L%d:",tl);
          emit("L%d:",end); }
    ;

/* ── Boolean (backpatch via BPList stored in bval) ── */
BOOLEXPR
    : EXPR LT  EXPR { BPList t=bp_make(code); emit("ifFalse %s < %s goto ",$1.place,$3.place);
                      $$.ts=t.start;$$.tl=t.len; $$.fs=t.start;$$.fl=t.len; }
    | EXPR GT  EXPR { BPList t=bp_make(code); emit("ifFalse %s > %s goto ",$1.place,$3.place);
                      $$.ts=t.start;$$.tl=t.len; $$.fs=t.start;$$.fl=t.len; }
    | EXPR LE  EXPR { BPList t=bp_make(code); emit("ifFalse %s <= %s goto ",$1.place,$3.place);
                      $$.ts=t.start;$$.tl=t.len; $$.fs=t.start;$$.fl=t.len; }
    | EXPR GE  EXPR { BPList t=bp_make(code); emit("ifFalse %s >= %s goto ",$1.place,$3.place);
                      $$.ts=t.start;$$.tl=t.len; $$.fs=t.start;$$.fl=t.len; }
    | EXPR EQ  EXPR { BPList t=bp_make(code); emit("ifFalse %s == %s goto ",$1.place,$3.place);
                      $$.ts=t.start;$$.tl=t.len; $$.fs=t.start;$$.fl=t.len; }
    | EXPR NE  EXPR { BPList t=bp_make(code); emit("ifFalse %s != %s goto ",$1.place,$3.place);
                      $$.ts=t.start;$$.tl=t.len; $$.fs=t.start;$$.fl=t.len; }
    | BOOLEXPR AND MARKER BOOLEXPR
        { BPList tl,fl1,fl2,tm;
          tl.start=$4.ts; tl.len=$4.tl;
          fl1.start=$1.fs; fl1.len=$1.fl;
          fl2.start=$4.fs; fl2.len=$4.fl;
          tm.start=$1.ts; tm.len=$1.tl;
          bp_patch(tm,$3);
          $$.ts=tl.start;$$.tl=tl.len;
          { BPList m=bp_merge(fl1,fl2); $$.fs=m.start;$$.fl=m.len; } }
    | BOOLEXPR OR  MARKER BOOLEXPR
        { BPList fl,tl1,tl2,fm;
          fl.start=$4.fs; fl.len=$4.fl;
          tl1.start=$1.ts; tl1.len=$1.tl;
          tl2.start=$4.ts; tl2.len=$4.tl;
          fm.start=$1.fs; fm.len=$1.fl;
          bp_patch(fm,$3);
          $$.fs=fl.start;$$.fl=fl.len;
          { BPList m=bp_merge(tl1,tl2); $$.ts=m.start;$$.tl=m.len; } }
    | NOT BOOLEXPR
        { $$.ts=$2.fs;$$.tl=$2.fl; $$.fs=$2.ts;$$.fl=$2.tl; }
    | LPAREN BOOLEXPR RPAREN { $$=$2; }
    ;

MARKER : { BPList m=bp_make(code); $$=code; emit("goto "); (void)m; } ;

/* ── IF / WHEN ── */
IF_OPEN
    : WHEN LPAREN BOOLEXPR RPAREN BEGIN_TOK
        { int tl=new_label();
          { BPList t; t.start=$3.ts; t.len=$3.tl; bp_patch(t,tl); }
          emit("L%d:",tl);
          $$.ts=$3.ts; $$.tl=$3.tl; $$.fs=$3.fs; $$.fl=$3.fl; }
    ;

IF_STMT
    : IF_OPEN STMTLIST END_TOK %prec LOWER_THAN_OTHERWISE
        { int end=new_label(), fl=new_label();
          emit("goto L%d",end);
          { BPList f; f.start=$1.fs; f.len=$1.fl; bp_patch(f,fl); }
          emit("L%d:",fl);
          emit("L%d:",end); }
    | IF_OPEN STMTLIST END_TOK OTHERWISE BEGIN_TOK
        { int el=new_label(), fl=new_label();
          emit("goto L%d_end",el);
          { BPList f; f.start=$1.fs; f.len=$1.fl; bp_patch(f,fl); }
          emit("L%d:",fl); }
      STMTLIST END_TOK
        { int end=new_label(); emit("L%d_end:",end); }
    ;

/* ── LOOP (while) ── */
LOOP_STMT
    : LOOP LPAREN
        { int cl=new_label(); push_cnt(cl); emit("L%d:",cl); }
      BOOLEXPR RPAREN BEGIN_TOK
        { int tl=new_label(); push_brk(new_label());
          { BPList t; t.start=$4.ts; t.len=$4.tl; bp_patch(t,tl); }
          emit("L%d:",tl); }
      STMTLIST END_TOK
        { int cl2=pop_cnt(), bl=pop_brk(), fl=new_label();
          emit("goto L%d",cl2);
          { BPList f; f.start=$4.fs; f.len=$4.fl; bp_patch(f,fl); }
          emit("L%d:",fl);
          if(bl>=0) emit("L%d:",bl); }
    ;

/* ── UNTIL (loop while condition is FALSE) ── */
UNTIL_STMT
    : UNTIL LPAREN
        { int cl=new_label(); push_cnt(cl); emit("L%d:",cl); }
      BOOLEXPR RPAREN BEGIN_TOK
        { int fl=new_label(); push_brk(new_label());
          { BPList f; f.start=$4.fs; f.len=$4.fl; bp_patch(f,fl); }
          emit("L%d:",fl); }
      STMTLIST END_TOK
        { int cl2=pop_cnt(), bl=pop_brk(), tl=new_label();
          emit("goto L%d",cl2);
          { BPList t; t.start=$4.ts; t.len=$4.tl; bp_patch(t,tl); }
          emit("L%d:",tl);
          if(bl>=0) emit("L%d:",bl); }
    ;

/* ── DO-WHILE (repeat) ── */
DOWHILE_STMT
    : REPEAT
        { int sl=new_label(); push_cnt(sl); push_brk(new_label()); emit("L%d:",sl); }
      BEGIN_TOK STMTLIST END_TOK
      LOOP LPAREN BOOLEXPR RPAREN DOLLAR
        { int cl=pop_cnt(), bl=pop_brk(), fl=new_label();
          { BPList t; t.start=$8.ts; t.len=$8.tl; bp_patch(t,cl); }
          { BPList f; f.start=$8.fs; f.len=$8.fl; bp_patch(f,fl); }
          emit("L%d:",fl);
          if(bl>=0) emit("L%d:",bl); }
    ;

/* ── FOR (iterate) ── */
FOR_STMT
    : ITERATE LPAREN
        IDENTIFIER IS EXPR DOLLAR
        BOOLEXPR DOLLAR
        FOR_STEP
      RPAREN
        { int cl=new_label(), tl=new_label();
          push_cnt(cl); push_brk(new_label());
          emit("%s = %s",$3,$5.place);
          emit("L%d_for:",cl);
          { BPList t; t.start=$7.ts; t.len=$7.tl; bp_patch(t,tl); }
          emit("L%d:",tl); }
      BEGIN_TOK STMTLIST END_TOK
        { int cl2=pop_cnt(), bl=pop_brk(), fl=new_label();
          emit("%s = %s",for_lhs,for_rhs);
          emit("goto L%d_for",cl2);
          { BPList f; f.start=$7.fs; f.len=$7.fl; bp_patch(f,fl); }
          emit("L%d:",fl);
          if(bl>=0) emit("L%d:",bl); }
    ;

FOR_STEP
    : IDENTIFIER IS EXPR
      { strncpy(for_lhs,$1,63); strncpy(for_rhs,$3.place,MAX_LINE-1); strcpy($$,""); }
    ;

/* ── SWITCH/CHOOSE ── */
SWITCH_STMT
    : SWITCH LPAREN EXPR RPAREN BEGIN_TOK
        { push_brk(new_label()); emit("switch_on %s",$3.place); }
      CASELIST END_TOK
        { int bl=pop_brk(); if(bl>=0) emit("L%d:",bl); }
    ;

CASELIST : CASELIST CASE_ITEM | CASE_ITEM ;
CASE_ITEM
    : CASE_TOK    NUMBER COLON { emit("case %s:",$2); } STMTLIST
    | DEFAULT_TOK        COLON { emit("default:"); }    STMTLIST
    ;

/* ── Break / Continue ── */
BREAK_STMT
    : BREAK_TOK DOLLAR
      { int bl=brtop>0?brk[brtop-1]:-1;
        if(bl<0) fprintf(stderr,"Err: exit outside loop line %d\n",yylineno);
        else emit("goto L%d",bl); }
    ;
CONTINUE_STMT
    : CONTINUE_TOK DOLLAR
      { int cl=cntop>0?cnt[cntop-1]:-1;
        if(cl<0) fprintf(stderr,"Err: skip outside loop line %d\n",yylineno);
        else emit("goto L%d",cl); }
    ;

/* ── Function declaration ── */
FUNC_DECL
    : FUNC DTYPE IDENTIFIER
        { strncpy(cur_func,$3,63); func_add($3,$2); push_scope(); emit("BeginFunc %s",$3); }
      LPAREN PLIST RPAREN
      BEGIN_TOK STMTLIST END_TOK
        { emit("EndFunc %s",cur_func); pop_scope(); cur_func[0]=0; }
    ;

PLIST : PLIST COMMA PARAM | PARAM | ;

PARAM
    : DTYPE IDENTIFIER
      { Func *f=func_get(cur_func);
        sym_put($2,$1,0,0,0);
        if(f) func_param(f,$2,$1);
        emit("PopParam %s",$2); }
    ;

/* ── Return ── */
RET_STMT
    : RET EXPR  DOLLAR { emit("return %s",$2.place); }
    | RET DOLLAR       { emit("return"); }
    ;

/* ── Standalone call ── */
CALL_STMT
    : CALL IDENTIFIER LPAREN { cur_argc=0; } ARGLIST RPAREN DOLLAR
      { Func *f=func_get($2);
        if(!f){fprintf(stderr,"Err: func '%s' undeclared line %d\n",$2,yylineno);error_flag=1;}
        else if(f->nparams!=cur_argc)
            fprintf(stderr,"Warn: '%s' expects %d args got %d line %d\n",$2,f->nparams,cur_argc,yylineno);
        emit("call %s",$2); }
    ;

ARGLIST
    : ARGLIST COMMA EXPR { emit("PushParam %s",$3.place); cur_argc++; }
    | EXPR               { emit("PushParam %s",$1.place); cur_argc++; }
    |
    ;

/* ── Expressions ── */
EXPR
    : EXPR PLUS TERM
      { char fo[64];
        if(fold($1.place,'+',$3.place,fo)){ strcpy($$.place,fo); }
        else { int t=new_temp(); sprintf($$.place,"t%d",t); emit("t%d = %s + %s",t,$1.place,$3.place); }
        strcpy($$.type,wider($1.type,$3.type)); }
    | EXPR MINUS TERM
      { char fo[64];
        if(fold($1.place,'-',$3.place,fo)){ strcpy($$.place,fo); }
        else { int t=new_temp(); sprintf($$.place,"t%d",t); emit("t%d = %s - %s",t,$1.place,$3.place); }
        strcpy($$.type,wider($1.type,$3.type)); }
    | EXPR AND EXPR
      { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,"bool");
        emit("t%d = %s && %s",t,$1.place,$3.place); }
    | EXPR OR EXPR
      { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,"bool");
        emit("t%d = %s || %s",t,$1.place,$3.place); }
    | EXPR LT EXPR
      { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,"bool");
        emit("t%d = %s < %s",t,$1.place,$3.place); }
    | EXPR GT EXPR
      { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,"bool");
        emit("t%d = %s > %s",t,$1.place,$3.place); }
    | EXPR LE EXPR
      { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,"bool");
        emit("t%d = %s <= %s",t,$1.place,$3.place); }
    | EXPR GE EXPR
      { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,"bool");
        emit("t%d = %s >= %s",t,$1.place,$3.place); }
    | EXPR EQ EXPR
      { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,"bool");
        emit("t%d = %s == %s",t,$1.place,$3.place); }
    | EXPR NE EXPR
      { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,"bool");
        emit("t%d = %s != %s",t,$1.place,$3.place); }
    | TERM { $$=$1; }
    ;

TERM
    : TERM MULT   FACTOR
      { char fo[64];
        if(fold($1.place,'*',$3.place,fo)){ strcpy($$.place,fo); }
        else { int t=new_temp(); sprintf($$.place,"t%d",t); emit("t%d = %s * %s",t,$1.place,$3.place); }
        strcpy($$.type,wider($1.type,$3.type)); }
    | TERM DIV    FACTOR
      { char fo[64];
        if(fold($1.place,'/',$3.place,fo)){ strcpy($$.place,fo); }
        else { int t=new_temp(); sprintf($$.place,"t%d",t); emit("t%d = %s / %s",t,$1.place,$3.place); }
        strcpy($$.type,wider($1.type,$3.type)); }
    | TERM MOD    FACTOR
      { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,"int");
        emit("t%d = %s %% %s",t,$1.place,$3.place); }
    | TERM LSHIFT FACTOR
      { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,$1.type);
        emit("t%d = %s << %s",t,$1.place,$3.place); }
    | TERM RSHIFT FACTOR
      { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,$1.type);
        emit("t%d = %s >> %s",t,$1.place,$3.place); }
    | TERM BAND   FACTOR
      { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,$1.type);
        emit("t%d = %s & %s",t,$1.place,$3.place); }
    | TERM BOR    FACTOR
      { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,$1.type);
        emit("t%d = %s | %s",t,$1.place,$3.place); }
    | TERM BXOR   FACTOR
      { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,$1.type);
        emit("t%d = %s ^ %s",t,$1.place,$3.place); }
    | FACTOR { $$=$1; }
    ;

FACTOR
    : NUMBER
      { strcpy($$.place,$1); strcpy($$.type,strchr($1,'.')?"float":"int"); }
    | CHARLIT
      { strcpy($$.place,$1); strcpy($$.type,"char"); }
    | IDENTIFIER
      { Entry *e=sym_get($1);
        if(!e){fprintf(stderr,"Err: '%s' undeclared line %d\n",$1,yylineno);error_flag=1;strcpy($$.type,"int");}
        else strcpy($$.type,e->type);
        strcpy($$.place,$1); }
    | IDENTIFIER LBRACKET EXPR RBRACKET
      { Entry *e=sym_get($1);
        if(!e){fprintf(stderr,"Err: '%s' undeclared line %d\n",$1,yylineno);error_flag=1;strcpy($$.type,"int");}
        else strcpy($$.type,e->type);
        { int t=new_temp(); sprintf($$.place,"t%d",t); emit("t%d = %s[%s]",t,$1,$3.place); } }
    | MINUS FACTOR %prec UMINUS
      { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,$2.type);
        emit("t%d = -%s",t,$2.place); }
    | BNOT FACTOR
      { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,$2.type);
        emit("t%d = ~%s",t,$2.place); }
    | NOT FACTOR
      { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,"bool");
        emit("t%d = !%s",t,$2.place); }
    | LPAREN EXPR RPAREN { $$=$2; }
    | SIZEOF LPAREN IDENTIFIER RPAREN
      { Entry *e=sym_get($3); int sz=4;
        if(e){ if(!strcmp(e->type,"char"))sz=1; else if(!strcmp(e->type,"short"))sz=2;
               else if(!strcmp(e->type,"double")||!strcmp(e->type,"long"))sz=8;
               if(e->is_array) sz*=e->array_size; }
        { int t=new_temp(); sprintf($$.place,"t%d",t); strcpy($$.type,"int"); emit("t%d = %d",t,sz); } }
    | CALL IDENTIFIER LPAREN { cur_argc=0; } ARGLIST RPAREN
      { Func *f=func_get($2);
        if(!f){fprintf(stderr,"Err: func '%s' undeclared line %d\n",$2,yylineno);error_flag=1;strcpy($$.type,"int");}
        else strcpy($$.type,f->ret);
        { int t=new_temp(); sprintf($$.place,"t%d",t); emit("t%d = call %s",t,$2); } }
    ;

%%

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
