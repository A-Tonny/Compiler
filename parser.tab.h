
/* A Bison parser, made by GNU Bison 2.4.1.  */

/* Skeleton interface for Bison's Yacc-like parsers in C
   
      Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.
   
   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.
   
   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.
   
   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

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


/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     MAIN = 258,
     KAZI_KUU = 259,
     INT = 260,
     NAMBARI = 261,
     BOOL = 262,
     BOOLI = 263,
     TRUE = 264,
     FALSE = 265,
     KWELI = 266,
     UONGO = 267,
     IF = 268,
     ELSE = 269,
     KAMA = 270,
     VINGINEVYO = 271,
     WHILE = 272,
     WAKATI = 273,
     RETURN = 274,
     RUDISHA = 275,
     PRINT = 276,
     CHAPISHA = 277,
     AND = 278,
     OR = 279,
     NOT = 280,
     NA = 281,
     AU = 282,
     SI = 283,
     PLUS = 284,
     MINUS = 285,
     MULT = 286,
     DIV = 287,
     ONGEZA = 288,
     TOA = 289,
     ZIDISHA = 290,
     GAWA = 291,
     ASSIGN = 292,
     KABIDHI = 293,
     GT = 294,
     LT = 295,
     GE = 296,
     LE = 297,
     EQ = 298,
     NE = 299,
     ZAIDI = 300,
     NDOGO_KULIKO = 301,
     ZAIDI_SAWA = 302,
     NDOGO_SAWA = 303,
     SAWA = 304,
     SI_SAWA = 305,
     SEMICOLON = 306,
     LPAREN = 307,
     RPAREN = 308,
     LBRACE = 309,
     RBRACE = 310,
     NUMBER = 311,
     IDENTIFIER = 312,
     STRING = 313,
     LOWER_THAN_ELSE = 314
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 1676 of yacc.c  */
#line 31 "parser.y"

    int ivalue; 
    double dvalue;
    char name[32];
    ASTNode *node;



/* Line 1676 of yacc.c  */
#line 120 "parser.tab.h"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif

extern YYSTYPE yylval;


