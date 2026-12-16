CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2

lab3: main.cpp ast.hpp interpreter.hpp codegen.hpp parser.tab.cpp lexer.cpp
	$(CXX) $(CXXFLAGS) main.cpp parser.tab.cpp lexer.cpp -o lab3

parser.tab.cpp: parser.y ast.hpp
	bison -Wall -Werror=conflicts-sr -Werror=conflicts-rr --defines=parser.tab.h -o parser.tab.cpp parser.y

parser.tab.h: parser.tab.cpp
	@test -f $@ || bison --defines=parser.tab.h -o parser.tab.cpp parser.y

lexer.cpp: lexer.l parser.tab.h
	flex -o lexer.cpp lexer.l

clean:
	rm -f lab3 parser.tab.cpp parser.tab.h lexer.cpp ast.html output.js

.PHONY: clean
