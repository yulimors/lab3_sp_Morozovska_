%option noyywrap noinput nounput never-interactive yylineno
%x COMMENT
%{
#include "parser.tab.h"
%}

%%

[ \t\r\n]+        ;
"//"[^\n]*         ;
"/*"               BEGIN(COMMENT);
<COMMENT>"*/"      BEGIN(INITIAL);
<COMMENT>\n        ;
<COMMENT>.         ;
<COMMENT><<EOF>>   { BEGIN(INITIAL); return INVALID; }
"int"              return INT;
"main"             return MAIN;
"if"               return IF
"else"             return ELSE;
"while"            return WHILE;;
"for"              return FOR;
"do"               return DO;
"return"           return RETURN;
"=="               return EQ;
"!="               return NE;
"<="               return LE;
">="               return GE;
"++"               return INC;
"--"               return DEC;
0|[1-9][0-9]*      { yylval.node = make("number", yytext); return NUMBER; }
0[0-9]+            return INVALID;
(break|continue|true|false|alignas|alignof|and|and_eq|asm) return INVALID;
(auto|bitand|bitor|bool|case|catch|char|char8_t|char16_t) return INVALID;
(char32_t|class|compl|concept|const|consteval|constexpr|constinit|const_cast) return INVALID;
(co_await|co_return|co_yield|decltype|default|delete|double|dynamic_cast|enum) return INVALID;
(explicit|export|extern|float|friend|goto|inline|long|mutable) return INVALID;
(namespace|new|noexcept|not|not_eq|nullptr|operator|or|or_eq) return INVALID;
(private|protected|public|register|reinterpret_cast|requires|short|signed|sizeof) return INVALID;
(static|static_assert|static_cast|struct|switch|template|this|thread_local|throw) return INVALID;
(try|typedef|typeid|typename|union|unsigned|using|virtual|void) return INVALID;
(volatile|wchar_t|xor|xor_eq) return INVALID;
[a-zA-Z_][a-zA-Z_0-9]* { yylval.node = make("var", yytext); return ID; }
[-+*/%(){};=<>]  return yytext[0];
.                 return INVALID;

%%
