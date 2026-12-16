#include "ast.hpp"
#include "interpreter.hpp"
#include "codegen.hpp"
#include "parser.tab.h"
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>

using namespace std;

extern Node* root;
extern FILE* yyin;

void saveTree(const Node* tree) {
    ifstream file("tree.html");
    if (!file)
        throw runtime_error("Cannot open tree.html");
    string html((istreambuf_iterator<char>(file)), {});
    const auto pos = html.find("__AST__");
    if (pos == string::npos)
        throw runtime_error("Invalid HTML template");
    html.replace(pos, 7, toJson(tree));
    ofstream out("ast.html");
    if (!(out << html))
        throw runtime_error("Cannot save ast.html");
}

int main(int argc, char** argv) {
    if (argc != 2) {
        cerr << "Usage: lab3 source.cpp\n";
        return 1;
    }
    try {
        filesystem::remove("ast.html");
        filesystem::remove("output.js");
        yyin = fopen(argv[1], "r");
        if (!yyin)
            throw runtime_error("Cannot open source file");
        int status = yyparse();
        fclose(yyin);
        if (status != 0 || !root)
            return 1;
        cout << "\nSyntax tree:\n";
        printTree(root, cout);
        saveTree(root);
        cout << "\nTree saved to ast.html\n";
        int result = Interpreter().run(root);
        ofstream js("output.js");
        generateJs(root, js);
        js.close();
        if (!js)
            throw runtime_error("Cannot save output.js");
        cout << "JavaScript saved to output.js\n";
        cout << "Result: " << result << '\n';
        return 0;
    } catch (const exception& error) {
        cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
