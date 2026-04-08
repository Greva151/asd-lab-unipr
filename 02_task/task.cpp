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


// AI-GENERATED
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


// AI-GENERATED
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


// AI-GENERATED
Node* buildBalancedBST(int arr[], int start, int end, Node* parent = NIL) {
    if (start > end)
        return NIL;

    int mid = start + (end - start) / 2;

    Node* node = new Node;
    node->value = arr[mid];
    node->parent = parent;
    node->left = NIL;
    node->right = NIL; 

    node->left = buildBalancedBST(arr, start, mid - 1, node);
    node->right = buildBalancedBST(arr, mid + 1, end, node);

    return node;
}


Tree* creationBinaryTreeBalanced(int size) {
  Tree *T = new Tree;
  T->root = NIL;
  int *arr = new int[size];
  
  for(int i = 0; i < size; i++)
    arr[i] = i;
  
  T->root = buildBalancedBST(arr, 0, size - 1); 

  delete [] arr; 
  return T;   
}


// Un numero è potenza di 2 se ha un solo bit
// a 1 nella rappresentazione binaria
bool isPowerOfTwo(int n) {
    if (n <= 0)
        return false;

    return (n & (n - 1)) == 0;
}


Tree* creationBinaryTreeComplete(int size) {
  if(!isPowerOfTwo(size + 1)) {
    cout << "Error: Size must be a power of 2^k - 1, your size: " << size << endl;
    return NIL; 
  }
  
  Tree *T = new Tree;
  T->root = NIL;
  int *arr = new int[size];
  
  for(int i = 0; i < size; i++)
    arr[i] = i;
  
  T->root = buildBalancedBST(arr, 0, size - 1); 

  delete [] arr; 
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
Node* getRandomNode(Tree *T, int dim) {
  int random = rand() % dim;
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


//////////////////////////////////////////////////
/// IF THE TREE IS COMPLETE
//////////////////////////////////////////////////

int countNodes(Node* node) {
    if (node == NIL)
        return 0;

    return 1 + countNodes(node->left) + countNodes(node->right);
}


bool isCompleteRec(Node *node, int index, int n) {
  if(node == NIL)
    return true;

  if(index >= n)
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

int lowest_common_ancestor(Node *node, int value1, int value2) {
  if(node == NIL)
    return -1; 

  if(value1 < node->value && value2 < node->value)
    return lowest_common_ancestor(node->left, value1, value2);

  if(value1 > node->value && value2 > node->value)
    return lowest_common_ancestor(node->right, value1, value2);

  return node->value; 
}


//////////////////////////////////////////////////
/// MAIN
//////////////////////////////////////////////////

int main() {
  srand(time(nullptr));
  cout << "task 2" << endl;
  

  // 1) flip:
  cout << "__FLIP__" << endl; 
  Tree *t = creationBinaryTree(DIM_BINARY_TREE);
  if(t == NIL) {
    cout << "Error: creation Tree" << endl;
    exit(-1);  
  }
  exportTreeToDot(t, "./dot/treeFlipBefore.dot");
  system("dot ./dot/treeFlipBefore.dot -Tpdf -o ./graph/graphFlipBefore.pdf"); 
  flip(t->root);  
  exportTreeToDot(t, "./dot/treeFlipAfter.dot");
  system("dot ./dot/treeFlipAfter.dot -Tpdf -o ./graph/graphFlipAfter.pdf");   
  cout << endl; 

  
  // 2) depth and height:
  cout << "__DEPTH_AND_HEIGHT__" << endl; 
  t = creationBinaryTree(DIM_BINARY_TREE);
  if(t == NIL) {
    cout << "Error: creation Tree" << endl;
    exit(-1);  
  }
  exportTreeToDot(t, "./dot/treeDepthHeight.dot");
  system("dot ./dot/treeDepthHeight.dot -Tpdf -o ./graph/graphiDepthHeight.pdf");
  depthHeightEachNode(t, t->root);      
  cout << endl; 


  // 3) balanced:
  cout << "__BALANCED__" << endl; 
  t = creationBinaryTreeBalanced(DIM_BINARY_TREE);
  if(t == NIL) {
    cout << "Error: creation Tree" << endl;
    exit(-1);  
  }
  exportTreeToDot(t, "./dot/treeBalanced.dot");
  system("dot ./dot/treeBalanced.dot -Tpdf -o ./graph/graphBalanced.pdf");
  cout << "Is tree balanced: " << (isBalanced(t) ? "yes" : "no") << endl; 
  cout << endl; 


  // 4) complete:
  cout << "__COMPLETE__" << endl; 
  int dim = 63; 
  t = creationBinaryTreeComplete(dim);
  if(t == NIL) {
    cout << "Error: creation Tree" << endl;
    exit(-1);  
  }
  exportTreeToDot(t, "./dot/treeComplete.dot");
  system("dot ./dot/treeComplete.dot -Tpdf -o ./graph/graphComplete.pdf");
  cout << "Is tree completed: " << (isComplete(t) ? "yes" : "no") << endl; 
  cout << endl; 

  // 5) lowest common ancestor:
  cout << "__LOWEST_COMMON_ANCHESTOR__" << endl;
  dim = 63; 
  t = creationBinaryTree(dim);
  if(t == NIL) {
    cout << "Error: creation Tree" << endl;
    exit(-1);  
  }
  Node *node; 
  int value1, value2;
  node = getRandomNode(t, dim);
  value1 = node->value;
  node = getRandomNode(t, dim);
  value2 = node->value; 

  int n = lowest_common_ancestor(t->root, value1, value2);
  cout << "Lowest Common Ancestor value: " << n << endl;
  cout << "Value1: " << value1 << endl;
  cout << "Value2: " << value2 << endl;  
  exportTreeToDot(t, "./dot/treeArchestor.dot");
  system("dot ./dot/treeArchestor.dot -Tpdf -o ./graph/graphArchestor.pdf");
  cout << endl; 
  
  // DELETE: 
  deleteBinaryTree(t->root); 
  delete t; 
  return 0; 
}
