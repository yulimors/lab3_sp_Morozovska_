#pragma once
#include <memory>
#include <string>
#include <vector>
#include <initializer_list>
#include <ostream>

using namespace std;

struct Node {
    string kind;
    string text;
    vector<Node*> children;
};

inline vector<unique_ptr<Node>> arena;

inline Node* make(string kind, string text = "",
                  initializer_list<Node*> children = {}) {
    arena.push_back(make_unique<Node>(Node{kind, text, children}));
    return arena.back().get();
}

inline string label(const Node* node) {
    if (node->kind == "number" || node->kind == "var" || node->kind == "op")
        return node->text;

    if (node->text.empty())
        return node->kind;

    return node->kind + " " + node->text;
}

inline void printTree(const Node* node, ostream& out, int depth = 0) {
    out << string(depth * 2, ' ') << label(node) << '\n';
    for (auto child : node->children)
        printTree(child, out, depth + 1);
}

inline string toJson(const Node* node) {
    string json = "{\"label\":\"" + label(node) + "\",\"children\":[";

    for (size_t i = 0; i < node->children.size(); i++) {
        if (i != 0)
            json += ",";
        json += toJson(node->children[i]);
    }

    return json + "]}";
}
