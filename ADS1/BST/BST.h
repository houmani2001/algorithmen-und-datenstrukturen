#pragma once
#include <iostream>
using namespace std;

struct node {
    int data;
    int height;
    node* left, * right;
};

class bst {
    node* root = nullptr;

public:
    node* find(int value);
    void insert(int value);
    void deleteValue(int value);         // öffentliche Delete-Methode
  
    void deleteNode(int value);
    void printInorder();
    void printPreorder();
    void printPostorder();
    void printLevelorder();

    ~bst();

private:
    void insert_impl(node* current, int value);
    void printInorderImpl(node* current);
    void printPreorderImpl(node* current);
    void printPostorderImpl(node* current);
    void destroyTree(node* current);
    int updateHeight(node* current);
    node* deleteNode(node* current, int value);   // private rekursive Methode
};
