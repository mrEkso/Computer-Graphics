#pragma once
// node.h
#ifndef NODE_H
#define NODE_H

#include <string>
#include <vector>
#include <ostream>
#include <unordered_map>
#include <stack>
#include <unordered_set>

class node {
private:
    static int node_id;  // Statische Variable zur Zählung der Knoten
    std::string name;
    std::vector<node*> children;

public:
    // Konstruktor
    node(const std::string& name = ""); // Default-Parameter für den Konstruktor

    // Virtueller Destruktor
    virtual ~node();

    // Methoden zur Manipulation und Abfrage des Knotennamens
    std::string get_name() const;
    void set_name(const std::string& new_name);

    // Methoden zur Verwaltung von Kindknoten
    size_t get_nr_children() const;
    node* get_child(size_t i) const;
    void add_child(node* child);

    static node* create_complete_tree(int nr_child_nodes, int tree_depth);  // Neue Methode

    void print(std::ostream& str, int indent = 0) const;  // Neue Print-Methode

    friend std::ostream& operator<< (std::ostream& os, const node& n);  // Überladung des Ausgabeoperators

    void traverseWithDetection(std::ostream& str, std::unordered_map<node*, bool>& visited, int indent = 0); // Traversierungsmethode für Zusatzaufgabe 1.3(1)

    static node* createTreeWithCycle(); // Baum mit einem Cycle für Aufgabe 1.3

    void iterativeTraverse();
};

#endif // NODE_H

