#include "bst.h"
#include <iostream>
#include <queue>
using namespace std;

node* bst::find(int value) {
    node* current = root;
    while (current != nullptr) {
        if (current->data == value) return current;
        else if (value < current->data) current = current->left;
        else current = current->right;
    }
    return nullptr;
}

void bst::insert(int value) {
    if (!root)
        root = new node{ value, 0, nullptr, nullptr };
    else
        insert_impl(root, value);
    updateHeight(root);
}

void bst::insert_impl(node* current, int value) {
    if (value < current->data) {
        if (!current->left)
            current->left = new node{ value, 0, nullptr, nullptr };
        else
            insert_impl(current->left, value);
    }
    else {
        if (!current->right)
            current->right = new node{ value, 0, nullptr, nullptr };
        else
            insert_impl(current->right, value);
    }
}

int bst::updateHeight(node* current) {
    if (current == nullptr) {
        return -1;
    }
    int leftHeight = updateHeight(current->left);
    int rightHeight = updateHeight(current->right);
    current->height = 1 + std::max(leftHeight, rightHeight);
    return current->height;
}


void bst::deleteNode(int value) {
    root = deleteNode(root, value);
    updateHeight(root);
}




void bst::deleteValue(int value) {

    root = deleteNode(root, value);
}

node* bst::deleteNode(node* current, int value) {
    if (!current) {
        std::cout << "Knoten wurde im Baum nicht gefunden" << std::endl;
        return nullptr;
    }

    if (value < current->data) {
        current->left = deleteNode(current->left, value);
    }
    else if (value > current->data) {
        current->right = deleteNode(current->right, value);
    }
    else {
        // Fall 1: Kein Kind
        if (!current->left && !current->right) {
            delete current;
            return nullptr;
        }
        // Fall 2: Ein Kind
        else if (!current->left) {
            node* temp = current->right;
            delete current;
            return temp;
        }
        else if (!current->right) {
            node* temp = current->left;
            delete current;
            return temp;
        }
        // Fall 3: Zwei Kinder
        else {
            // Initialisierung: Nachfolger = kleinstes Element im rechten Teilbaum
            node* parentOfSuccessor = current;
            node* successor = current->right;

            // Suche den Successor (kleinstes Element im rechten Teilbaum)
            while (successor->left) {
                parentOfSuccessor = successor;
                successor = successor->left;
            }

            // Successor aus seinem alten Platz entfernen
            if (parentOfSuccessor != current) {
                // Successor war weiter unten im Baum
                parentOfSuccessor->left = successor->right;

                // Successor bekommt current->right, weil er jetzt an die Stelle von current tritt
                successor->right = current->right;
            }

            // Successor bekommt in jedem Fall den linken Teilbaum von current
            successor->left = current->left;

            // current wird gelöscht
            delete current;

            updateHeight(successor);

            return successor;
        }



       

    }

    //updateHeight(current);
    return current;
}




bst::~bst() {
    destroyTree(root);
}

void bst::destroyTree(node* current) {
    if (current) {
        destroyTree(current->left);
        destroyTree(current->right);
        delete current;
    }
}

void bst::printInorder() {
    printInorderImpl(root);
    cout << endl;
}

void bst::printInorderImpl(node* current) {
    if (current) {
        printInorderImpl(current->left);
        cout << current->data << " ";
        printInorderImpl(current->right);
    }
}

void bst::printPreorder() {
    printPreorderImpl(root);
    cout << endl;
}

void bst::printPreorderImpl(node* current) {
    if (current) {
        cout << current->data << " ";
        printPreorderImpl(current->left);
        printPreorderImpl(current->right);
    }
}

void bst::printPostorder() {
    printPostorderImpl(root);
    cout << endl;
}

void bst::printPostorderImpl(node* current) {
    if (current) {
        printPostorderImpl(current->left);
        printPostorderImpl(current->right);
        cout << current->data << " ";
    }
}

void bst::printLevelorder() {
    if (!root) return;
    queue<node*> q;
    q.push(root);
    while (!q.empty()) {
        node* current = q.front(); q.pop();
        cout << current->data << " ";
        if (current->left) q.push(current->left);
        if (current->right) q.push(current->right);
    }
    cout << endl;
}
