#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>


#include "RedBlackBST.h"

RedBlackBST::RedBlackBST()
{
    root = nullptr;
}

bool RedBlackBST::isRED(Node* x)
{
    if (x == nullptr)
        return false;
    return x->color == RED;
}

Node* RedBlackBST::rotateLeft(Node* h) {
    // Linksrotation um h
    Node* x = h->right;
    h->right = x->left;
    x->left = h;
    x->color = h->color;
    h->color = RED;
    // Unterbaumgrößen anpassen
    x->N = h->N;
    h->N = 1 + size(h->left) + size(h->right);
    return x;
}

Node* RedBlackBST::rotateRight(Node* h) {
    Node* x = h->left;
    h->left = x->right;
    x->right = h;
    x->color = h->color;
    h->color = RED;
    // Unterbaumgrößen anpassen
    x->N = h->N;
    h->N = 1 + size(h->left) + size(h->right);
    return x;
}

void RedBlackBST::flipColors(Node* h) {
    // Teilen eines 4-Knotens in zwei 2-Knoten:
    // Der schwarze Knoten 'h' wird rot, seine beiden roten Kinder werden schwarz.
    h->color = RED;
    if (h->left)  h->left->color = BLACK;
    if (h->right) h->right->color = BLACK;
}
// RedBlackBST.cpp (Auszug)

// public in RedBlackBST.cpp
bool RedBlackBST::insert(int key) {
    // Top-Down insert, Bottom-Up fixup
    RedBlackInsert(root, key, /*sw=*/0);
    // Wurzel immer schwarz
    if (root) root->color = BLACK;
    return true;
}

// private Helfer in RedBlackBST.cpp
void RedBlackBST::RedBlackInsert(Node*& h, int key, bool sw) {
    // 1) Blatt erreicht?
    if (h == nullptr) {
        h = new Node(key, /*val=*/key, /*N=*/1, RED);
        return;
    }

    // 2) Top-Down: 4-Knoten splitten
    if (isRED(h->left) && isRED(h->right)) {
        // h wird rot, seine Kinder schwarz
        flipColors(h);
    }

    // 3) Abstieg
    if (key < h->key) {
        RedBlackInsert(h->left, key, /*sw=*/0);

        // 4a) Bottom-Up: einfacher Rechts-Fall?
        if (isRED(h) && isRED(h->left) && sw) {
            h = rotateRight(h);
        }
        // 4b) Bottom-Up: LL-Doppel-Rotation?
        if (isRED(h->left) && isRED(h->left->left)) {
            h = rotateRight(h);
            // recolor nach Doppelrotation
            h->color = BLACK;
            h->right->color = RED;
        }
    }
    else if (key > h->key) {
        RedBlackInsert(h->right, key, /*sw=*/1);

        // 4c) Bottom-Up: einfacher Links-Fall?
        if (isRED(h) && isRED(h->right) && !sw) {
            h = rotateLeft(h);
        }
        // 4d) Bottom-Up: RR-Doppel-Rotation?
        if (isRED(h->right) && isRED(h->right->right)) {
            h = rotateLeft(h);
            // recolor nach Doppelrotation
            h->color = BLACK;
            h->left->color = RED;
        }
    }
    else {
        // key schon vorhanden
        return;
    }

    // Teilbaumgröße aktualisieren
    h->N = 1 + size(h->left) + size(h->right);
}




int RedBlackBST::size()
{
    return size(root);
}

int RedBlackBST::size(Node* h)
{
    if (h == nullptr)
        return 0;
    else
        return h->N;
}


void RedBlackBST::print() {
    // Levelorder-Ausgabe als 2-3-4-Baum
    std::queue<Node*> q;
    std::queue<int>   lvl;
    int currentLevel = -1;
    int L;
    Node* h = root;

    if (h == nullptr) {
        std::cout << "Baum ist leer!" << std::endl;
        return;
    }

    q.push(h);
    lvl.push(0);

    while (!q.empty()) {
        h = q.front(); q.pop();
        L = lvl.front(); lvl.pop();

        // Niveauwechsel
        if (L != currentLevel) {
            std::cout << std::endl << "Niveau " << L << ": ";
            currentLevel = L;
        }

        // Ausgabe des 2-er, 3-er oder 4-er Knoten
        std::cout << "(";
        // linkes rotes Kind?
        if (h->left && h->left->color == RED) {
            std::cout << h->left->key << ", ";
            // schwarze Nachfolger des linken roten Knotens in die Queue legen
            if (h->left->left) {
                q.push(h->left->left);
                lvl.push(L + 1);
            }
            if (h->left->right) {
                q.push(h->left->right);
                lvl.push(L + 1);
            }
        }
        else {
            if (h->left) {
                q.push(h->left);
                lvl.push(L + 1);
            }
        }

        // schwarzen Knoten ausgeben
        std::cout << h->key;

        // rechter Nachfolger ist rot. Dann diesen ausgeben und die
        // schwarzen Nachfolger des roten Knotens in die Queue legen
        if (h->right && h->right->color == RED) {
            std::cout << ", " << h->right->key;
            // schwarze Kindknoten des rechten Nachfolgers in die Queue
            if (h->right->left) {
                q.push(h->right->left);
                lvl.push(L + 1);
            }
            if (h->right->right) {
                q.push(h->right->right);
                lvl.push(L + 1);
            }
        }
        else {
            if (h->right) {
                q.push(h->right);
                lvl.push(L + 1);
            }
        }

        std::cout << ") ";
    }

    std::cout << std::endl;
}

