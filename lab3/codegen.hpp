#pragma once
#include "ast.hpp"
#include <set>

using namespace std;

inline string jsName(const string& name) {
    static const set<string> reserved = {
        "await", "debugger", "eval", "arguments", "function", "let",
        "Math", "Number", "null", "finally", "var", "with", "yield",
        "implements", "interface",
        "package", "enum", "export", "import", "extends", "super", "delete",
        "instanceof", "typeof", "in"
    };
    return reserved.count(name) ? "$" + name : name;
}

inline string jsExpr(const Node* node, bool condition = false) {
    const string& op = node->text;
    const auto& parts = node->children;

    if (node->kind == "number") return op;
    if (node->kind == "var") return jsName(op);
    if (parts.size() == 1) return "(" + op + jsExpr(parts[0]) + ")";

    string left = jsExpr(parts[0]);
    string right = jsExpr(parts[1]);
    if (op == "/") return "Math.trunc(" + left + " / " + right + ")";
    if (op == "==" || op == "!=" || op == "<" || op == ">" || op == "<=" || op == ">=") {
        string comparison = left + " " + (op == "==" ? "===" : op == "!=" ? "!==" : op) + " " + right;
        return condition ? comparison : "Number(" + comparison + ")";
    }
    return "(" + left + " " + op + " " + right + ")";
}

inline string jsUpdate(const Node* node) {
    string name = jsName(node->text);
    if (node->kind == "int") return "let " + name + " = " + jsExpr(node->children[0]);
    if (node->kind == "=") return name + " = " + jsExpr(node->children[0]);
    return name + node->kind;
}

inline void jsStmt(const Node* node, ostream& out, int depth);

inline void jsBlock(const Node* node, ostream& out, int depth) {
    out << "{\n";
    for (auto child : node->children)
        jsStmt(child, out, depth + 1);
    out << string(depth * 4, ' ') << "}";
}

inline void jsStmt(const Node* node, ostream& out, int depth) {
    const string& kind = node->kind;
    const auto& parts = node->children;
    out << string(depth * 4, ' ');

    if (kind == "block") {
        jsBlock(node, out, depth);
    } else if (kind == "if" || kind == "while") {
        out << kind << " (" << jsExpr(parts[0], true) << ") ";
        jsBlock(parts[1], out, depth);
        if (parts.size() == 3) {
            out << " else ";
            jsBlock(parts[2], out, depth);
        }
    } else if (kind == "for") {
        out << "for (" << jsUpdate(parts[0]) << "; " << jsExpr(parts[1], true)
            << "; " << jsUpdate(parts[2]) << ") ";
        jsBlock(parts[3], out, depth);
    } else if (kind == "do-while") {
        out << "do ";
        jsBlock(parts[0], out, depth);
        out << " while (" << jsExpr(parts[1], true) << ");";
    } else if (kind == "return") {
        out << "return " << jsExpr(parts[0]) << ";";
    } else {
        out << jsUpdate(node) << ";";
    }
    out << '\n';
}

inline bool endsWithReturn(const Node* node) {
    const auto& parts = node->children;
    if (node->kind == "return") return true;
    if (node->kind == "block")
        return !parts.empty() && endsWithReturn(parts.back());
    if (node->kind == "if" && parts.size() == 3)
        return endsWithReturn(parts[1]) && endsWithReturn(parts[2]);
    return false;
}

inline void generateJs(const Node* root, ostream& out) {
    out << "function main() {\n";
    for (auto child : root->children[0]->children)
        jsStmt(child, out, 1);
    if (!endsWithReturn(root->children[0]))
        out << "    return 0;\n";
    out << "}\n\n";
    out << "console.log(\"Result: \" + main());\n";
}
