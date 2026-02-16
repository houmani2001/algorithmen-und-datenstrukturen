// Node.h
#pragma once

const bool RED = true;
const bool BLACK = false;

class Node
{
public:
    int   key;    // Schlüssel
    int   val;    // Nutzdaten
    Node* left;   // linker Teilbaum
    Node* right;  // rechter Teilbaum
    int   N;      // Größe des Teilbaums
    bool  color;  // Farbe der anbindenden Kante

    // Default‐Konstruktor
    Node();

    // "Vollwertiger" Konstruktor
    Node(int key, int val, int N, bool color);
};
