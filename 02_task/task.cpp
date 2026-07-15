/*
@authors:
  - Gregorio Maria Vallé - 375889
*/

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <sys/stat.h>
#include <unistd.h>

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

void createDotOutputDirectories() {
  mkdir("dot", 0755);
  mkdir("graph", 0755);
  mkdir("graph/flip", 0755);
  mkdir("graph/depth-height", 0755);
  mkdir("graph/balance", 0755);
  mkdir("graph/complete", 0755);
  mkdir("graph/ancestor", 0755);  
}

void renderDotToPdf(const string &dotFilename, const string &pdfFilename) {
  string command = "dot " + dotFilename + " -Tpdf -o " + pdfFilename;

  if (system(command.c_str()) != 0)
    cerr << "Errore nella generazione del file " << pdfFilename << endl;
}

// AI-GENERATED
void writeDotNodes(ofstream &out, Node *node, int &nullCount) {
  if (node == nullptr)
    return;

  // definizione del nodo corrente
  out << "    node" << node << " [label=\"" << node->value << "\"];\n";

  // figlio sinistro
  if (node->left != nullptr) {
    out << "    node" << node << " -> node" << node->left
        << " [label=\"L\"];\n";
    writeDotNodes(out, node->left, nullCount);
  } else {
    out << "    null" << nullCount << " [shape=point];\n";
    out << "    node" << node << " -> null" << nullCount << " [label=\"L\"];\n";
    nullCount++;
  }

  // figlio destro
  if (node->right != nullptr) {
    out << "    node" << node << " -> node" << node->right
        << " [label=\"R\"];\n";
    writeDotNodes(out, node->right, nullCount);
  } else {
    out << "    null" << nullCount << " [shape=point];\n";
    out << "    node" << node << " -> null" << nullCount << " [label=\"R\"];\n";
    nullCount++;
  }
}

// AI-GENERATED
void exportTreeToDot(Tree *tree, const string &filename) {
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

Node *creationNode(int value, Node *parent = NIL) {
  Node *new_node = new Node();
  new_node->value = value;
  new_node->parent = parent;
  new_node->left = NIL;
  new_node->right = NIL;
  return new_node;
}

Node *buildBT(int arr[], int start, int end, Node *parent = NIL) {
  if (start > end)
    return NIL;

  int mid = start + (end - start) / 2;
  Node *node = creationNode(arr[mid], parent);

  node->left = buildBT(arr, start, mid - 1, node);
  node->right = buildBT(arr, mid + 1, end, node);

  return node;
}

Tree *creationBinaryTree(int size) {
  Tree *T = new Tree;
  T->root = NIL;
  int *arr = new int[size];

  for (int i = 0; i < size; i++)
    arr[i] = i;

  T->root = buildBT(arr, 0, size - 1);

  delete[] arr;
  return T;
}

// Un numero è potenza di 2 se ha un solo bit
// a 1 nella rappresentazione binaria
bool isPowerOfTwo(int n) {
  if (n <= 0)
    return false;

  return (n & (n - 1)) == 0;
}

Tree *creationBinaryTreeComplete(int size) {
  if (!isPowerOfTwo(size + 1)) {
    cout << "Error: Size must be a power of 2^k - 1, your size: " << size
         << endl;
    return NIL;
  }

  Tree *T = new Tree;
  T->root = NIL;
  int *arr = new int[size];

  for (int i = 0; i < size; i++)
    arr[i] = i;

  T->root = buildBT(arr, 0, size - 1);

  delete[] arr;
  return T;
}

void deleteBinaryTree(Node *node) {
  if (node == NIL)
    return;

  deleteBinaryTree(node->left);
  deleteBinaryTree(node->right);

  delete node;
}

// used to test correctness of depth and height
Node *getRandomNode(Tree *T, int dim) {
  int random = rand() % dim;
  Node *node = T->root;
  Node *before_node = NIL;

  for (int i = 0; i < random && node != NIL; i++) {
    before_node = node;
    node = (rand() % 2 ? node->left : node->right);
  }

  if (node == NIL)
    return before_node;
  return node;
}

//////////////////////////////////////////////////
/// FLIP ALBERO
//////////////////////////////////////////////////

void flip(Node *node) {
  if (node == NIL)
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
  if (root == NIL)
    return -1;

  if (root == node)
    return d;

  int left = depth(root->left, node, d + 1);
  if (left != -1)
    return left;

  return depth(root->right, node, d + 1);
}

int height(Node *root) {
  if (root == NIL)
    return 0;

  int left = height(root->left);
  int right = height(root->right);

  return 1 + (left > right ? left : right);
}

void depthHeightEachNode(Tree *T, Node *node) {
  if (node == NIL)
    return;

  cout << "Value node: " << node->value << endl;
  cout << "Arches depth : " << depth(T->root, node) << endl;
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
  if (node == NIL)
    return 0;

  int leftHeight = checkHeight(node->left);
  if (leftHeight == -1)
    return -1;

  int rightHeight = checkHeight(node->right);
  if (rightHeight == -1)
    return -1;

  if (abs(leftHeight - rightHeight) > 1)
    return -1;

  return 1 + max(leftHeight, rightHeight);
}

bool isBalanced(Tree *T) { return checkHeight(T->root) != -1; }

//////////////////////////////////////////////////
/// IF THE TREE IS COMPLETE
//////////////////////////////////////////////////

int countNodes(Node *node) {
  if (node == NIL)
    return 0;

  return 1 + countNodes(node->left) + countNodes(node->right);
}

bool isCompleteRec(Node *node, int index, int n) {
  if (node == NIL)
    return true;

  if (index >= n)
    return false;

  return isCompleteRec(node->left, 2 * index + 1, n) &&
         isCompleteRec(node->right, 2 * index + 2, n);
}

bool isComplete(Tree *T) {
  int n = countNodes(T->root);
  return isCompleteRec(T->root, 0, n);
}

//////////////////////////////////////////////////
/// LOWEST COMMON ANCESTOR
//////////////////////////////////////////////////

bool findNode(Node *node, int value) {
  if (node == NIL)
    return false; 
  if (node->value == value)
    return true; 

  return findNode(node->left, value) || 
      findNode(node->right, value); 
}

int lowestCommonAncestor(Node *node, int v1, int v2) {
  if (node == NIL)
    return -1;

  if(node->value == v1 || node->value == v2)
    return node->value;

  if((findNode(node->left, v1) && findNode(node->right, v2)) ||
      (findNode(node->left, v2) && findNode(node->right, v1)))
    return node->value;
  else if (findNode(node->left, v1) &&
           (findNode(node->left, v2)))
    return lowestCommonAncestor(node->left, v1, v2);
  else
    return lowestCommonAncestor(node->right, v1, v2);  
}


////////////////////////////////////////////////
/// MAIN
//////////////////////////////////////////////////

static void stampa_menu(void) {
    cout << endl; 
    cout << "=== MENU ===" << endl; 
    cout << "-1. Flip albero" << endl; 
    cout << "-2. Profondita' e Altezza di ogni nodo" << endl;
    cout << "-3. IsBalanced: verifica la funzione che\
 restituisce se l'albero è bilanciato o meno" << endl; 
    cout << "-4. IsComplete: verifica la funzione che\
 restituisce se l'albero è completo o meno" << endl; 
    cout << "-5. Lowest Common Ancestor" << endl; 
    cout << "-h Stampa il menu" << endl; 
    cout << endl;    
}

void freeTheMemory(Tree *t) {
  deleteBinaryTree(t->root);
  delete t;  
}

void flip(void) {
  cout << "==== __FLIP__ ====" << endl;
  Tree *t = creationBinaryTree(DIM_BINARY_TREE);
  
  if (t == NIL) {
    cout << "Error: creation Tree" << endl;
    exit(-1);
  }
  
  exportTreeToDot(t, "./dot/treeFlipBefore.dot");
  renderDotToPdf("./dot/treeFlipBefore.dot", "./graph/flip/flipBefore.pdf");

  flip(t->root);
  
  exportTreeToDot(t, "./dot/treeFlipAfter.dot");
  renderDotToPdf("./dot/treeFlipAfter.dot", "./graph/flip/flipAfter.pdf");

  cout << endl;
  freeTheMemory(t); 
}

void depthAndHeight(void) {
  cout << "==== __DEPTH_AND_HEIGHT__ ====" << endl;
  Tree *t = creationBinaryTree(DIM_BINARY_TREE); 
  
  if (t == NIL) {
    cout << "Error: creation Tree" << endl;
    exit(-1);
  }
  
  exportTreeToDot(t, "./dot/treeDepthHeight.dot");
  renderDotToPdf("./dot/treeDepthHeight.dot", "./graph/depth-height/depthHeight.pdf");

  depthHeightEachNode(t, t->root);

  cout << endl;
  freeTheMemory(t); 
}

void balance(void) { 
  cout << "==== __BALANCED__ ====" << endl;
  Tree *t = creationBinaryTree(DIM_BINARY_TREE);
  
  if (t == NIL) {
    cout << "Error: creation Tree" << endl;
    exit(-1);
  }
  
  exportTreeToDot(t, "./dot/treeBalanced.dot");
  renderDotToPdf("./dot/treeBalanced.dot", "./graph/balance/balanced.pdf");

  cout << "Is tree balanced: " << (isBalanced(t) ? "yes" : "no") << endl << endl;
  freeTheMemory(t); 
}

void complete(void) {
  cout << "==== __COMPLETE__ ====" << endl;

  int dim = 63;
  Tree *t = creationBinaryTreeComplete(dim);
  
  if (t == NIL) {
    cout << "Error: creation Tree" << endl;
    exit(-1);
  }
  
  exportTreeToDot(t, "./dot/treeComplete.dot");
  renderDotToPdf("./dot/treeComplete.dot", "./graph/complete/complete.pdf");

  cout << "Is tree completed: " << (isComplete(t) ? "yes" : "no") << endl << endl;
  freeTheMemory(t); 
}

void ancestor(void) {
  cout << "==== __LOWEST_COMMON_ANCESTOR__ ====" << endl;

  int dim = 63;
  Tree *t = creationBinaryTree(dim);
  
  if (t == NIL) {
    cout << "Error: creation Tree" << endl;
    exit(-1);
  }
  
  Node *node;
  int value1, value2;
  node = getRandomNode(t, dim);
  value1 = node->value;
  node = getRandomNode(t, dim);
  value2 = node->value;

  int n = lowestCommonAncestor(t->root, value1, value2);
  cout << "Lowest Common Ancestor value: " << n << endl;
  cout << "Value1: " << value1 << endl;
  cout << "Value2: " << value2 << endl;
  
  exportTreeToDot(t, "./dot/treeArchestor.dot");
  renderDotToPdf("./dot/treeArchestor.dot", "./graph/ancestor/archestor.pdf");
  cout << endl;
  freeTheMemory(t); 
}

int main(int argc, char *argv[]) {
  srand(time(nullptr));
  
  cout << "==== TASK 2 ====" << endl;
  createDotOutputDirectories();
  stampa_menu(); 

  int opzione;

  while((opzione = getopt(argc, argv, "12345h")) != -1) {
      switch (opzione) {
        case '1':
          
          flip();
           
          break;
        case '2':

          depthAndHeight(); 
          
          break;
        case '3':

          balance(); 
          
          break;
        case '4':

          complete(); 
          
          break;
        case '5':

          ancestor(); 
          
          break;
        case 'h':
          stampa_menu();
          break;
        default:
          stampa_menu(); 
      }
  }
  
  return 0;
}
