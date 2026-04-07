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


// used to test correctness of depth and height
Node* getRandomNode(Tree *T) {
  int random = rand() % DIM_BINARY_TREE;
  Node *node = T->root;
  Node *before_node = NIL;  
  for(int i = 0; i < random && node != NIL; i++) {
    before_node = node; 
    node = (rand() % 2 ? node->left : node->right);
  }
  if(node == NIL)
    return before_node;
  return node;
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


//////////////////////////////////////////////////
/// CALCOLO PROFONDITA' E ALTEZZA
//////////////////////////////////////////////////

int depth(Node *root, Node *node, int d = 0) {
  if(root == NIL)
    return -1;

  if(root == node)
    return d;

  int left = depth(root->left, node, d + 1);
  if(left != -1)
    return left;
  return depth(root->right, node, d + 1); 
}


int height(Node *root) {
  if(root == NIL)
    return 0;
  int left = height(root->left);
  int right = height(root->right);
  return 1 + (left > right ? left : right); 
}


void depthHeightEachNode(Tree *T, Node *node) {
  if(node == NIL)
    return; 
  cout << "Value node:" << node->value << endl;
  int arches_depth = depth(T->root, node);
  cout << "Arches depth: " << arches_depth << endl;
  cout << "Height: " << height(node) << endl;
  cout << endl;
  depthHeightEachNode(T, node->left);
  depthHeightEachNode(T, node->right); 
}


//////////////////////////////////////////////////
/// IF THE TREE IS BALANCED
//////////////////////////////////////////////////

// O(n) perché se il sotto albero è già sbilanciato
// allora non continui la ricerca
int checkHeight(Node *node) {
  if(node == NIL)
    return 0;

  int leftHeight = checkHeight(node->left);
  if(leftHeight == -1)
    return -1;

  int rightHeight = checkHeight(node->right);
  if(rightHeight == -1)
    return -1;

  if(abs(leftHeight - rightHeight) > 1)
    return -1;

  return 1 + max(leftHeight, rightHeight); 
}


bool isBalanced(Tree *T) {
  return checkHeight(T->root) != -1; 
}


int main() {
  srand(time(nullptr));
  cout << "task 2" << endl;
  Tree *t = creationBinaryTree(DIM_BINARY_TREE);   

  // 1) flip:
  // exportTreeToDot(t, "treeBefore.dot");
  // system("dot treeBefore.dot -Tpdf -o graphBefore.pdf"); 
  // flip(t->root); 
  // cout << endl; 
  // exportTreeToDot(t, "treeAfter.dot");
  // system("dot treeAfter.dot -Tpdf -o graphAfter.pdf");   

  // 2) depth:
  exportTreeToDot(t, "tree.dot");
  system("dot tree.dot -Tpdf -o graph.pdf");
  depthHeightEachNode(t, t->root);      

  deleteBinaryTree(t->root); 
  delete t; 
  return 0; 
}
