/*
@authors:
  - Stevan Music
  - Gregorio Maria Vallé
*/

#include <iostream>
using namespace std;

struct Node {
  int value;
  Node *parent;
  Node *left;
  Node *right; 
}; 

struct Tree {
  Node *root; 
}; 

#define NIL nullptr
#define DIM_BINARY_TREE 50


void printBinaryTree(Node *node) {
    if (node == NIL)
        return;

    cout << node->value << endl; 
    printBinaryTree(node->left);
    // cout << node->value << endl;
    printBinaryTree(node->right);
}

void insertBinaryTree(Tree *T, Node *new_node) {
  Node *x = T->root;
  Node *y = NIL;

  while(x != NIL) {
    y = x;
    if(new_node->value < x->value)
      x = x->left;
    else
      x = x->right;
  }
  
  new_node->parent = y;
  
  if(y == NIL)
    T->root = new_node;
  else if(new_node->value < y->value)
    y->left = new_node;
  else
    y->right = new_node; 
}

Tree* creationBinaryTree(int size) {
  Tree *T = new Tree;
  T->root = NIL;
  for(int i = 0; i < size; i++) {
    int random_number = rand() % size;
    Node *new_node = new Node;
    new_node->value = random_number;
    new_node->parent = NIL;
    new_node->left = NIL;
    new_node->right = NIL;  
    insertBinaryTree(T, new_node);  
  }
  return T;   
}

void deleteBinaryTree(Node *node) {
  if(node == NIL)
    return;
  deleteBinaryTree(node->left);
  deleteBinaryTree(node->right);
  delete node; 
}


int main() {
  srand(time(nullptr));
  cout << "task 2" << endl;
  Tree *t = creationBinaryTree(DIM_BINARY_TREE); 
  printBinaryTree(t->root);  

  deleteBinaryTree(t->root); 
  delete t; 
  return 0; 
}
