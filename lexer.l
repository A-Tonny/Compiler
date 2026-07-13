%option yylineno
%option noyywrap

%{
#include "global.h"
#include "parser.tab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern Language current_lang; /* defined in parser.y */
%}

%%

"+"                 { return PLUS; }
"-"                 { return MINUS; }
"*"                 { return MULT; }
"/"                 { return DIV; }
"="                 { return ASSIGN; }

";"                 { return SEMICOLON; }
"("                 { return LPAREN; }
")"                 { return RPAREN; }
"{"                 { return LBRACE; }
"}"                 { return RBRACE; }

">="                { return GE; }
"<="                { return LE; }
"=="                { return EQ; }
"!="                { return NE; }
">"                 { return GT; }
"<"                 { return LT; }

"\""[^"]*"\"" { 
    int len = strlen(yytext);
    if (len >= 2) {
        int copylen = len - 2;
        if (copylen >= sizeof(yylval.name)) copylen = sizeof(yylval.name)-1;
        strncpy(yylval.name, yytext+1, copylen);
        yylval.name[copylen] = '\0';
    } else {
        yylval.name[0] = '\0';
    }
    return STRING;
}

[0-9]+\.[0-9]+      { yylval.dvalue = atof(yytext); return NUMBER; }
[0-9]+              { yylval.dvalue = atoi(yytext); return NUMBER; }

[a-zA-Z_][a-zA-Z0-9_]* {

    /* ===== Types ===== */
    if (strcmp(yytext, "int") == 0)        return INT;
    if (strcmp(yytext, "nambari") == 0)    return INT;

    if (strcmp(yytext, "bool") == 0)       return BOOL;
    if (strcmp(yytext, "booli") == 0)      return BOOL;

    /* ===== Boolean constants ===== */
    if (strcmp(yytext, "true") == 0)  { yylval.ivalue = 1; return TRUE; }
    if (strcmp(yytext, "kweli") == 0) { yylval.ivalue = 1; return TRUE; }

    if (strcmp(yytext, "false") == 0) { yylval.ivalue = 0; return FALSE; }
    if (strcmp(yytext, "uongo") == 0) { yylval.ivalue = 0; return FALSE; }

    /* ===== Control ===== */
    if (strcmp(yytext, "if") == 0)           return IF;
    if (strcmp(yytext, "kama") == 0)         return IF;

    if (strcmp(yytext, "else") == 0)         return ELSE;
    if (strcmp(yytext, "vinginevyo") == 0)   return ELSE;

    if (strcmp(yytext, "while") == 0)        return WHILE;
    if (strcmp(yytext, "wakati") == 0)       return WHILE;

    if (strcmp(yytext, "return") == 0)       return RETURN;
    if (strcmp(yytext, "rudisha") == 0)      return RETURN;

    /* ===== Logic ===== */
    if (strcmp(yytext, "and") == 0)  return AND;
    if (strcmp(yytext, "na") == 0)   return AND;

    if (strcmp(yytext, "or") == 0)   return OR;
    if (strcmp(yytext, "au") == 0)   return OR;

    if (strcmp(yytext, "not") == 0)  return NOT;
    if (strcmp(yytext, "si") == 0)   return NOT;

    /* ===== IO ===== */
    if (strcmp(yytext, "print") == 0)      return PRINT;
    if (strcmp(yytext, "chapisha") == 0)   return PRINT;

    /* ===== Main ===== */
    if (strcmp(yytext, "main") == 0)       return MAIN;
    if (strcmp(yytext, "kazi_kuu") == 0)   return KAZI_KUU;

    /* ===== Assignment ===== */
    if (strcmp(yytext, "kabidhi") == 0)    return ASSIGN;
    if (strcmp(yytext, "zaidi") == 0) return GT;
    if (strcmp(yytext, "ndogo_kuliko") == 0) return LT;
    if (strcmp(yytext, "zaidi_sawa") == 0) return GE;
    if (strcmp(yytext, "ndogo_sawa") == 0) return LE;
    if (strcmp(yytext, "sawa") == 0) return EQ;
    if (strcmp(yytext, "si_sawa") == 0) return NE;

    /* ===== Default: identifier ===== */
    strncpy(yylval.name, yytext, sizeof(yylval.name)-1);
    yylval.name[sizeof(yylval.name)-1] = '\0';
    return IDENTIFIER;
}

[ \t\n]+            { /* ignore whitespace */ }

. { printf("Unknown character: '%s' (line %d)\n", yytext, yylineno); }

%%
