%code requires {
#include "ast.hpp"
}
%code {
#include <iostream>

using namespace std;

int yylex();
void yyerror(const char* message);
extern int yylineno;
Node* root = nullptr;
}

%define lr.type lalr
%define parse.error detailed
%expect 0
%union {
    Node* node;
}

%token <node> NUMBER ID
%token INT MAIN IF ELSE WHILE FOR DO RETURN INVALID
%token EQ NE LE GE INC DEC
%type <node> block statements stmt decl update for_init expr

%left EQ NE
%left '<' '>' LE GE
%left '+' '-'
%left '*' '/' '%'
%precedence UNARY

%%

program: INT MAIN '(' ')' block { root = make("main", "", {$5}); };

block: '{' statements '}' { $$ = $2; };

statements: %empty { $$ = make("block"); }
          | statements stmt { $1->children.push_back($2); $$ = $1; }
          ;

stmt: decl ';' { $$ = $1; }
    | update ';' { $$ = $1; }
    | block { $$ = $1; }
    | IF '(' expr ')' block { $$ = make("if", "", {$3, $5}); }
    | IF '(' expr ')' block ELSE block { $$ = make("if", "", {$3, $5, $7}); }
    | WHILE '(' expr ')' block { $$ = make("while", "", {$3, $5}); }
    | DO block WHILE '(' expr ')' ';' { $$ = make("do-while", "", {$2, $5}); }
    | FOR '(' for_init ';' expr ';' update ')' block
        { $$ = make("for", "", {$3, $5, $7, $9}); }
    | RETURN expr ';' { $$ = make("return", "", {$2}); }
    ;

decl: INT ID '=' expr { $$ = make("int", $2->text, {$4}); };

update: ID '=' expr { $$ = make("=", $1->text, {$3}); }
      | ID INC { $$ = make("++", $1->text); }
      | INC ID { $$ = make("++", $2->text); }
      | ID DEC { $$ = make("--", $1->text); }
      | DEC ID { $$ = make("--", $2->text); }
      ;

for_init: decl { $$ = $1; }
        | update { $$ = $1; }
        ;

expr: NUMBER { $$ = $1; }
    | ID { $$ = $1; }
    | '(' expr ')' { $$ = $2; }
    | expr '+' expr { $$ = make("op", "+", {$1, $3}); }
    | expr '-' expr { $$ = make("op", "-", {$1, $3}); }
    | expr '*' expr { $$ = make("op", "*", {$1, $3}); }
    | expr '/' expr { $$ = make("op", "/", {$1, $3}); }
    | expr '%' expr { $$ = make("op", "%", {$1, $3}); }
    | expr EQ expr { $$ = make("op", "==", {$1, $3}); }
    | expr NE expr { $$ = make("op", "!=", {$1, $3}); }
    | expr '<' expr { $$ = make("op", "<", {$1, $3}); }
    | expr '>' expr { $$ = make("op", ">", {$1, $3}); }
    | expr LE expr { $$ = make("op", "<=", {$1, $3}); }
    | expr GE expr { $$ = make("op", ">=", {$1, $3}); }
    | '-' expr %prec UNARY { $$ = make("op", "-", {$2}); }
    | '+' expr %prec UNARY { $$ = make("op", "+", {$2}); }
    ;

%%

void yyerror(const char* message) {
    cerr << "Syntax error, line " << yylineno << ": " << message << '\n';
}
