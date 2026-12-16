#pragma once
#include "ast.hpp"
#include <map>
#include <optional>
#include <stdexcept>
#include <limits>

using namespace std;

class Interpreter {
    vector<map<string, optional<int>>> scopes;
    int result = 0;
    int steps = 0;

    int& variable(const string& name) {
        for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
            auto found = it->find(name);
            if (found != it->end()) {
                if (!found->second)
                    throw runtime_error("Uninitialized variable: " + name);
                return *found->second;
            }
        }
        throw runtime_error("Undeclared variable: " + name);
    }

    int checked(long long value) {
        if (value < numeric_limits<int>::min() ||
            value > numeric_limits<int>::max())
            throw runtime_error("Integer overflow");
        return static_cast<int>(value);
    }

    int eval(const Node* node) {
        const auto& op = node->text;
        if (node->kind == "number") {
            if (op.size() > 10)
                throw runtime_error("Integer overflow");
            return checked(stoll(op));
        }
        if (node->kind == "var")
            return variable(op);

        if (op == "-" && node->children.size() == 1 &&
            node->children[0]->kind == "number" &&
            node->children[0]->text == "2147483648")
            return numeric_limits<int>::min();

        long long left = eval(node->children[0]);
        if (node->children.size() == 1)
            return checked(op == "-" ? -left : left);
        long long right = eval(node->children[1]);
        if (op == "+") return checked(left + right);
        if (op == "-") return checked(left - right);
        if (op == "*") return checked(left * right);
        if (op == "/" || op == "%") {
            if (right == 0)
                throw runtime_error("Division by zero");
            checked(left / right);
            return op == "/" ? left / right : left % right;
        }
        if (op == "==") return left == right;
        if (op == "!=") return left != right;
        if (op == "<") return left < right;
        if (op == ">") return left > right;
        if (op == "<=") return left <= right;
        if (op == ">=") return left >= right;
        throw runtime_error("Unknown operator");
    }

    bool execute(const Node* node) {
        if (++steps > 1000000)
            throw runtime_error("Execution limit exceeded");
        const string& kind = node->kind;
        const auto& parts = node->children;

        if (kind == "main")
            return execute(parts[0]);

        if (kind == "block") {
            scopes.emplace_back();
            bool returned = false;
            for (auto child : parts) {
                if (execute(child)) {
                    returned = true;
                    break;
                }
            }
            scopes.pop_back();
            return returned;
        }
        if (kind == "int") {
            auto [it, inserted] = scopes.back().emplace(node->text, nullopt);
            if (!inserted)
                throw runtime_error("Redeclared variable: " + node->text);
            it->second = eval(parts[0]);
        } else if (kind == "=") {
            variable(node->text) = eval(parts[0]);
        } else if (kind == "++" || kind == "--") {
            int& value = variable(node->text);
            value = checked(static_cast<long long>(value) + (kind == "++" ? 1 : -1));
        } else if (kind == "if") {
            if (eval(parts[0])) return execute(parts[1]);
            if (parts.size() == 3) return execute(parts[2]);
        } else if (kind == "while") {
            while (eval(parts[0]))
                if (execute(parts[1])) return true;
        } else if (kind == "do-while") {
            do {
                if (execute(parts[0])) return true;
            } while (eval(parts[1]));
        } else if (kind == "for") {
            scopes.emplace_back();
            execute(parts[0]);
            for (auto child : parts[3]->children)
                if (parts[0]->kind == "int" && child->kind == "int" && child->text == parts[0]->text)
                    throw runtime_error("Redeclared variable: " + child->text);
            bool returned = false;
            while (eval(parts[1])) {
                if (execute(parts[3])) {
                    returned = true;
                    break;
                }
                execute(parts[2]);
            }
            scopes.pop_back();
            return returned;
        } else if (kind == "return") {
            result = eval(parts[0]);
            return true;
        } else {
            throw runtime_error("Unknown statement");
        }
        return false;
    }

public:
    int run(const Node* root) {
        execute(root);
        return result;
    }
};
