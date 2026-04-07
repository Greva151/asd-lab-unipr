/*
@authors:
  - Stevan Music
  - Gregorio Maria Vallé
*/

#include <iostream>
#include <fstream>
#include <cstdlib>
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

void writeDotNodes(ofstream& out, Node* node, int& nullCount) {
    if (node == nullptr)
        return;

    // definizione del nodo corrente
    out << "    node" << node << " [label=\"" << node->value << "\"];\n";

    // figlio sinistro
    if (node->left != nullptr) {
        out << "    node" << node << " -> node" << node->left << " [label=\"L\"];\n";
        writeDotNodes(out, node->left, nullCount);
    } else {
        out << "    null" << nullCount << " [shape=point];\n";
        out << "    node" << node << " -> null" << nullCount << " [label=\"L\"];\n";
        nullCount++;
    }

    // figlio destro
    if (node->right != nullptr) {
        out << "    node" << node << " -> node" << node->right << " [label=\"R\"];\n";
        writeDotNodes(out, node->right, nullCount);
    } else {
        out << "    null" << nullCount << " [shape=point];\n";
        out << "    node" << node << " -> null" << nullCount << " [label=\"R\"];\n";
        nullCount++;
    }
}

void exportTreeToDot(Tree* tree, const string& filename) {
    ofstream out(filename);

    if (!out) {
        cerr << "Errore nell'apertura del file " << filename << endl;
        return;
    }

    out << "digraph BST {\n";
    out << "    node [fontname=\"Arial\", shape=circle];\n";
    out << "    edge [fontname=\"Arial\"];\n";

    if (tree == nullptr || tree->root == nullptr) {
        out << "\n";
    } else {
        int nullCount = 0;
        writeDotNodes(out, tree->root, nullCount);
    }

    out << "}\n";
    out.close();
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


//////////////////////////////////////////////////
/// FLIP ALBERO
//////////////////////////////////////////////////

void flip(Node *node) {
  if(node == NIL)
    return; 
  Node *tmp;
  tmp = node->left;
  node->left = node->right;
  node->right = tmp;

  flip(node->left);
  flip(node->right);  
}

int main() {
  srand(time(nullptr));
  cout << "task 2" << endl;
  Tree *t = creationBinaryTree(DIM_BINARY_TREE);   

  // 1) flip:
  exportTreeToDot(t, "treeBefore.dot");
  system("dot treeBefore.dot -Tpdf -o graphBefore.pdf"); 
  flip(t->root); 
  cout << endl; 
  exportTreeToDot(t, "treeAfter.dot");
  system("dot treeAfter.dot -Tpdf -o graphAfter.pdf");   

  deleteBinaryTree(t->root); 
  delete t; 
  return 0; 
}
