/*
  @author:
    - Gregorio Maria Vallé - 375889
*/

#include <cmath>
#include <fstream>
#include <iostream>
#include <stdexcept>

using namespace std;

////////////////////////////////////////////////////
/// Definizione della struttura dati GRAPH
////////////////////////////////////////////////////

struct node {
  int index;
  int val;
  float d;
  node *pi;
  int heap_pos;
};

struct adjacent_node {
  node *vertex;
  float weight;
  adjacent_node *next;
};

struct list {
  adjacent_node *head;
};

struct Graph {
  node *V;
  list *E;
  int size;
};

Graph G;

////////////////////////////////////////////////////
/// Definizione della struttura dati HEAP
////////////////////////////////////////////////////

#define HEAP_MAX_SIZE 256

struct Heap {
  int size;
  int *buff;
};

////////////////////////////////////////////////////
/// Funzioni strutturali per la struct GRAPH
////////////////////////////////////////////////////

node *createVertex(void) {
  node *vertex = new node[G.size];

  for (int i = 0; i < G.size; ++i) {
    vertex[i].index = i;
    vertex[i].val = 2 * i;
  }

  return vertex;
}

list *createEdge(void) {
  list *arches = new list[G.size];

  for (int i = 0; i < G.size; ++i)
    arches[i].head = nullptr;

  return arches;
}

void deleteAdjacency(adjacent_node *cursor) {
  while (cursor != nullptr) {
    adjacent_node *copy = cursor;
    cursor = cursor->next;
    delete copy;
  }
}

void deleteEdges(void) {
  for (int i = 0; i < G.size; ++i)
    deleteAdjacency(G.E[i].head);
  delete[] G.E;
}

void deleteNodes(void) { delete[] G.V; }

/* è ogni nodo è collegato al successivo nell'array e l'ultimo
 * è collegato al primo. Ogni nuovo EDGES viene aggiunto in testa
 * alla lista. Nel caso in cui il numero di nodi sia = 1, il nodo
 * punta a se stesso */
void linkVertexWithSuccessor(int v) {
  adjacent_node *adjacent = new adjacent_node;

  adjacent->vertex = &G.V[(v + 1) % G.size];
  adjacent->next = G.E[v].head;

  G.E[v].head = adjacent;
}

void createGraph(int n) {
  G.size = n;
  G.V = createVertex();
  G.E = createEdge();

  for (int i = 0; i < n; ++i)
    linkVertexWithSuccessor(i);
}

void deleteGraph(void) {
  deleteEdges();
  deleteNodes();
}

////////////////////////////////////////////////////
/// Funzioni strutturali per la struct HEAP
////////////////////////////////////////////////////

int parentIdx(const Heap &H, int n) {
  /* nel caso in cui `n` dovesse essere maggiore della
   * dimensione dell'HEAP allora restituisce `-1` */
  if (n >= H.size)
    return -1;
  if (n == 0)
    return -1;
  return (n - 1) / 2;
}

int childLeftIdx(const Heap &H, int n) {
  if (2 * n + 1 >= H.size)
    return -1;
  return 2 * n + 1;
}

int childRightIdx(const Heap &H, int n) {
  if (2 * n + 2 >= H.size)
    return -1;
  return 2 * n + 2;
}

void heapSwap(Heap *H, int i, int j) {
  int tmp = H->buff[i];
  H->buff[i] = H->buff[j];
  H->buff[j] = tmp;
}

/* controlla se il nodo in posizione `n` è un nodo interno o meno
 * nel caso in cui lo sia restituisce 0 altrimenti 1 */
bool isLeaf(const Heap &H, int n) { return (childLeftIdx(H, n) == -1); }

/* devo manterene la proprietà dell'HEAP quindi controllo
 * che il padre sia più grande del figlio, altrimenti li
 * scambio fino a quando non arrivo alla root */
void maxHeapifyUP(Heap *H, int node) {
  while (node != 0) {
    int parent = parentIdx(*H, node);

    /* il padre è maggiore del figlio */
    if (H->buff[parent] >= H->buff[node])
      return;

    heapSwap(H, parent, node);

    node = parent;
  }
}

void heapInsert(Heap *H, int elem) {
  if (H->size >= HEAP_MAX_SIZE)
    throw std::runtime_error(
        "error function `heapInsert(Heap *H, int elem)`: l'heap è pieno");

  int i = H->size;
  H->size++;

  H->buff[i] = elem;

  maxHeapifyUP(H, i);
}

void increaseKey(Heap *H, int node, int key) {
  if (node < 0 || node >= H->size)
    throw std::runtime_error("error function `increaseKey(Heap *H, int nodo, "
                             "int key)`: index node outofbound");

  if (H->buff[node] > key)
    throw std::runtime_error("error function `increaseKey(Heap *H, int nodo, "
                             "int key)`: la chiave non è più grande");

  H->buff[node] = key;

  maxHeapifyUP(H, node);
}

/* devo manterene la proprietà dell'HEAP quindi controllo
 * dalla root che tutti i figli siano più piccoli altrimenti
 * li scambio */
void maxHeapifyDOWN(Heap *H, int node) {
  /* mi fermo alla foglia*/
  while (!isLeaf(*H, node)) {

    int best = node;
    int childL = childLeftIdx(*H, node);
    int childR = childRightIdx(*H, node);

    /* prendo sempre il max tra figlio destro e sinistro */
    if (H->buff[childL] > H->buff[best])
      best = childL;

    if (childR != -1 && H->buff[childR] > H->buff[best])
      best = childR;

    /* scambio node con swap */
    heapSwap(H, node, best);
    node = best;
  }
}

int heapRemoveMax(Heap *H) {
  if (H->size <= 0)
    throw std::runtime_error(
        "error function `heapRemoveMax(Heap *H)`: l'heap è vuoto");

  /* metto la foglia più a destra al posto di root e
   * decremento la dimensione dell'HEAP */
  H->buff[0] = H->buff[H->size - 1];
  H->size--;

  maxHeapifyDOWN(H, 0);
  return 0;
}

////////////////////////////////////////////////////
/// Shortest path (Dijkstra)
////////////////////////////////////////////////////

void initializeSingleSource(int s) {
  for (int i = 0; i < G.size; ++i) {
    G.V[i].d = INFINITY;
    G.V[i].pi = nullptr;
  }
  G.V[s].d = 0;
}

/* restituisce il peso dell'arco tra due vertici, nel caso in cui non
 * trovi l'arco restituisce un'eccezzione */
float w(int u, int v) {
  adjacent_node *adjacent = G.E[u].head;

  while (adjacent != nullptr)
    if (adjacent->vertex->index == G.V[v].index)
      return adjacent->weight;

  throw std::runtime_error("error function `float w(int u, int v)`: non ha "
                           "trovato l'arco tra `u` e `v`");
}

void relax(int u, int v) {
  if (G.V[v].d > G.V[u].d + w(u, v)) {
    G.V[v].d = G.V[u].d + w(u, v);
    G.V[v].pi = &G.V[u];
  }
}

void shortestPath(int s) {
  initializeSingleSource(s);

  /*
   * S = 0
   * Q = 0
   */

  for (int i = 0; i < G.size; ++i) {
    continue;
  }
}

ofstream output_graph;

int main(int argc, char **argv) {
  cout << "hello world!" << endl;
  return 0;
}
