%{
#include "y.tab.h"
#include <string.h>
%}

%option noyywrap
%option yylineno

%x BLOCK_COMMENT

%%

[ \t\r]+                ;
\n                      ;
"//".*                  ;

"'''"                   { BEGIN(BLOCK_COMMENT); }
<BLOCK_COMMENT>"'''"    { BEGIN(INITIAL); }
<BLOCK_COMMENT>\n       ;
<BLOCK_COMMENT>.        ;

"int"                   { return INT_TYPE; }
"float"                 { return FLOAT_TYPE; }
"char"                  { return CHAR_TYPE; }
"double"                { return DOUBLE_TYPE; }
"long"                  { return LONG_TYPE; }
"short"                 { return SHORT_TYPE; }
"void"                  { return VOID_TYPE; }
"bool"                  { return BOOL_TYPE; }

":="                    { return IS; }
"say"                   { return SHOW; }
"while"                 { return LOOP; }
"do"                    { return REPEAT; }
"foreach"               { return ITERATE; }
"check"                 { return WHEN; }
"else"                  { return OTHERWISE; }
"{"                     { return BEGIN_TOK; }
"}"                     { return END_TOK; }
"define"                { return FUNC; }
"give"                  { return RET; }
"invoke"                { return CALL; }
"const"                 { return CONST_TOK; }
"switch"                { return SWITCH; }
"case"                  { return CASE_TOK; }
"default"               { return DEFAULT_TOK; }
"stop"                  { return BREAK_TOK; }
"next"                  { return CONTINUE_TOK; }
"sizeof"                { return SIZEOF; }
"unless"                { return UNLESS; }
"until"                 { return UNTIL; }
"ask"                   { return INPUT; }
"true"                  { strncpy(yylval.str,"1",255); return NUMBER; }
"false"                 { strncpy(yylval.str,"0",255); return NUMBER; }

"eq"                    { return EQ; }
"ne"                    { return NE; }
"lt"                    { return LT; }
"gt"                    { return GT; }
"le"                    { return LE; }
"ge"                    { return GE; }

"+="                    { return PLUS_ASN; }
"-="                    { return MINUS_ASN; }
"*="                    { return MULT_ASN; }
"/="                    { return DIV_ASN; }
"%="                    { return MOD_ASN; }
"++"                    { return INC; }
"--"                    { return DEC; }

"&&"                    { return AND; }
"||"                    { return OR; }
"<="                    { return LE; }
">="                    { return GE; }
"=="                    { return EQ; }
"!="                    { return NE; }
"<<"                    { return LSHIFT; }
">>"                    { return RSHIFT; }

"+"                     { return PLUS; }
"-"                     { return MINUS; }
"*"                     { return MULT; }
"/"                     { return DIV; }
"%"                     { return MOD; }
"&"                     { return BAND; }
"|"                     { return BOR; }
"^"                     { return BXOR; }
"~"                     { return BNOT; }
"!"                     { return NOT; }
"<"                     { return LT; }
">"                     { return GT; }

"("                     { return LPAREN; }
")"                     { return RPAREN; }
"["                     { return LBRACKET; }
"]"                     { return RBRACKET; }
","                     { return COMMA; }
";"                     { return DOLLAR; }
":"                     { return COLON; }

'[^'\\\n]'              { strncpy(yylval.str, yytext, 255); yylval.str[255]=0; return CHARLIT; }
'\\[nrt\\0]'            { strncpy(yylval.str, yytext, 255); yylval.str[255]=0; return CHARLIT; }
\"[^"\n]*\"             { strncpy(yylval.str, yytext, 255); yylval.str[255]=0; return STRING; }

hex[0-9a-fA-F]+         { snprintf(yylval.str,255,"%ld",strtol(yytext+3,NULL,16)); return NUMBER; }
oct[0-7]+               { snprintf(yylval.str,255,"%ld",strtol(yytext+3,NULL,8));  return NUMBER; }
bin[01]+                { snprintf(yylval.str,255,"%ld",strtol(yytext+3,NULL,2));  return NUMBER; }

[0-9]+"."[0-9]+         { strncpy(yylval.str, yytext, 255); yylval.str[255]=0; return NUMBER; }
[0-9]+                  { strncpy(yylval.str, yytext, 255); yylval.str[255]=0; return NUMBER; }

[a-zA-Z_][a-zA-Z0-9_]* { strncpy(yylval.str, yytext, 255); yylval.str[255]=0; return IDENTIFIER; }

.                       { fprintf(stderr, "Lexer: unexpected '%s' line %d\n", yytext, yylineno); }

%%
