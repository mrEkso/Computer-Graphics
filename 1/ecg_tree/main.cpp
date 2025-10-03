#include <iostream>
#include "tree/node.h"

int main() {
    /* Aufgabe1.1 */
	std::cout << "========= Aufgabe 1.1 =========" << std::endl;

    // Erstellen einen Wurzelknoten mit dem Namen "Root"
    node* root1 = new node("root");

    // Fügen einige Kinder hinzu
    root1->add_child(new node("left child"));
    root1->add_child(new node("right child"));

    // Zeigen einige Informationen an
    std::cout << "Root Name: " << root1->get_name() << std::endl;
    std::cout << "Anzahl der Kinder von Root: " << root1->get_nr_children() << std::endl;

    // Zugriff auf einzelne Kinder und Namen setzen
    node* child1 = root1->get_child(0);

    // Versuchen, auf ein nicht vorhandenes Kind zuzugreifen
    node* child4 = root1->get_child(3);
    if (child4 == nullptr) {
        std::cout << "Zugriff auf nicht vorhandenes Kind: nullptr" << std::endl;
    }

    // Destruktor wird aufgerufen, der alle Kinder löscht
    delete root1;

    /* Aufgabe1.2 */
	std::cout << "========= Aufgabe 1.2 =========" << std::endl;
    node* root2 = node::create_complete_tree(2, 4);  // Erstellt einen Baum mit 2 Kindern pro Knoten und einer Tiefe von 4

    std::cout << "Root Name: " << root2->get_name() << std::endl;
    std::cout << "Anzahl der Kinder von Root: " << root2->get_nr_children() << std::endl;

    // Ausgabe beginnt ab Node 4, weil 3 nodes schon erstellt wurden.
    std::cout << *root2;  // Ausgabe des Baumes

    /* Aufgabe1.3 */
	std::cout << "========= Aufgabe 1.3 =========" << std::endl;
    node* root3 = node::createTreeWithCycle();
    std::unordered_map<node*, bool> visited;
    root3->traverseWithDetection(std::cout, visited);
    visited.clear(); // Variable visited muss vor dem Benutzung neuer Traversierungsmethode aufgeräumt werden
    root3->iterativeTraverse();

    return 0;
}