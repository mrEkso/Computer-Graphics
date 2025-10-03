// node.cpp
#include "pch.h"
#include "node.h"
#include <iostream>
#include <sstream>

int node::node_id = 0;  // Initialisierung der statischen Variable

// Konstruktor
node::node(const std::string& name) {
    node_id++;  // Erhöhung der Knoten-ID für jeden neuen Knoten
    if (name.empty()) {
        std::stringstream str_sm;
        str_sm << node_id;
        std::string node_id_str = str_sm.str();
        this->name = "node_" + node_id_str;
    }
    else {
        this->name = name;
    }

}

// Destruktor
node::~node() {
    std::cout << "enter ~node() of \"" << name << "\"" << std::endl;
    for (node* child : children) {
        delete child;
    }
    std::cout << "leave ~node() of \"" << name << "\"" << std::endl;
}

// Gibt den Namen des Knotens zurück
std::string node::get_name() const {
    return name;
}

// Setzt den Namen des Knotens
void node::set_name(const std::string& new_name) {
    name = new_name;
}

// Gibt die Anzahl der Kindknoten zurück
size_t node::get_nr_children() const {
    return children.size();
}

// Gibt den Zeiger auf das i-te Kind zurück
node* node::get_child(size_t i) const {
    if (i < children.size()) {
        return children[i];
    }
    return nullptr;
}

// Fügt ein neues Kind hinzu
void node::add_child(node* child) {
    children.push_back(child);
}
node* node::create_complete_tree(int nr_child_nodes, int tree_depth) {
    node* root = new node();
    if (tree_depth > 1) {
        for (int i = 0; i < nr_child_nodes; ++i) {
            node* child = create_complete_tree(nr_child_nodes, tree_depth - 1);
            root->add_child(child);
        }
    }
    return root;
}

void node::print(std::ostream& str, int indent) const {
    for (int i = 0; i < indent; ++i) str << " ";
    str << name << std::endl;
    for (node* child : children) {
        child->print(str, indent + 2);  // Erhöhen die Einrückung für Kindknoten
    }
}

std::ostream& operator<<(std::ostream& os, const node& n) {
    n.print(os);
    return os;
}

void node::traverseWithDetection(std::ostream& str, std::unordered_map<node*, bool>& visited, int indent){
      // Initialisierung der Mape
        if (visited[this]) {
            std::cout << "Cycle detected to node: " << this->get_name() << "\n";
            return;
    }
    for (int i = 0; i < indent; ++i) str << " ";
    str << name << std::endl;
    visited[this] = true;
    for (node* child : children) {
        child->traverseWithDetection(str, visited, indent + 2);
    }

}

node* node::createTreeWithCycle() {
    node* root = new node("1");
    node* node2 = new node("2");
    node* node3 = new node("3");
    node* node4 = new node("4");

    root->add_child(node2);
    root->add_child(node3);
    node2->add_child(node4);
    node3->add_child(node4);
    node4->add_child(node2);

    return root;
}

void node::iterativeTraverse() {
    std::stack<std::pair<node*, int>> stack;
    std::unordered_map<node*, bool> visited;

    stack.push({ this, 0 }); 

    while (!stack.empty()) {
        std::pair<node*, int> top = stack.top();
        node* current = top.first;
        int level = top.second;
        stack.pop();

        if (visited[current]) {
            std::cout << "Cycle detected at node: " << current->get_name() << std::endl;
            continue; // Überspringen das weitere Durchlaufen dieses Nodes
        }

        std::cout << std::string(level * 2, ' ') << current->get_name() << std::endl;
        visited[current] = true; // Node als besucht markieren

        // Kindknoten zum Stack hinzufügen 
        for (int i = current->children.size() - 1; i >= 0; --i) {
            stack.push({ current->children[i], level + 1 });
        }
    }
}

