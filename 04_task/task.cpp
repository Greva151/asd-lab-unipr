/*
  @author:
    - Gregorio Maria Vallé - 375889
*/

#include <cmath>
#include <cstdlib>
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
  /* indica la posizione del vertice all'interno dell'heap
   * nel caso in cui `heap_pos = -1` significa che il nodo
   * è già stato estratto e quindi appartiene a S */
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

#include "graph_dot.h"

////////////////////////////////////////////////////
/// Definizione della struttura dati HEAP
////////////////////////////////////////////////////

struct Heap {
  int size;
  /* indica la dimensione dell'array `buff` */
  int capacity;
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
    vertex[i].d = 0;
    vertex[i].heap_pos = -1;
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
  adjacent->weight = 1 + rand() % 10;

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

  G.V[H->buff[i]].heap_pos = i;
  G.V[H->buff[j]].heap_pos = j;
}

/* controlla se il nodo in posizione `n` è un nodo interno o meno
 * nel caso in cui lo sia restituisce 0 altrimenti 1 */
bool isLeaf(const Heap &H, int n) { return (childLeftIdx(H, n) == -1); }

/* devo manterene la proprietà dell'HEAP quindi controllo
 * che il padre sia più piccolo del figlio, altrimenti li
 * scambio fino a quando non arrivo alla root */
void minHeapifyUP(Heap *H, int node) {
  while (node != 0) {
    int parent = parentIdx(*H, node);

    /* il padre è minore del figlio */
    if (G.V[H->buff[parent]].d <= G.V[H->buff[node]].d)
      return;

    heapSwap(H, parent, node);

    node = parent;
  }
}

void heapInsert(Heap *H, int elem) {
  if (H->size >= H->capacity)
    throw std::runtime_error(
        "error function `heapInsert(Heap *H, int elem)`: l'heap è pieno");

  int i = H->size;
  H->size++;

  H->buff[i] = elem;
  G.V[H->buff[i]].heap_pos = i;

  minHeapifyUP(H, i);
}

/* la `d` del vertice `v` è appena diminuita (int relax):
 * lo faccio risalire nell'HEAP fino alla posizione corretta */
void decreaseKey(Heap *H, int v) {
  int pos = G.V[v].heap_pos;

  if (pos < 0 || pos >= H->size)
    throw std::runtime_error("error function `decreaseKey(Heap *H, int v)`: il "
                             "vertice non è nell'heap");

  minHeapifyUP(H, pos);
}

/* devo manterene la proprietà dell'HEAP quindi controllo
 * dalla root che tutti i figli siano più grandi altrimenti
 * li scambio */
void minHeapifyDOWN(Heap *H, int node) {
  /* mi fermo alla foglia*/
  while (!isLeaf(*H, node)) {

    int best = node;
    int childL = childLeftIdx(*H, node);
    int childR = childRightIdx(*H, node);

    /* prendo sempre il min tra figlio destro e sinistro */
    if (G.V[H->buff[childL]].d < G.V[H->buff[best]].d)
      best = childL;

    if (childR != -1 && G.V[H->buff[childR]].d < G.V[H->buff[best]].d)
      best = childR;

    if (best == node)
      return;

    /* scambio node con swap */
    heapSwap(H, node, best);
    node = best;
  }
}

int heapRemoveMin(Heap *H) {
  if (H->size <= 0)
    throw std::runtime_error(
        "error function `heapRemoveMin(Heap *H)`: l'heap è vuoto");

  /* metto la foglia più a destra al posto di root e
   * decremento la dimensione dell'HEAP */
  int min = H->buff[0];
  G.V[min].heap_pos = -1;
  H->size--;

  /* nel caso in cui l'heap sia di un solo elemento rimetterei
   * in cima lo stesso identico elemento */
  if (H->size > 0) {
    H->buff[0] = H->buff[H->size];
    G.V[H->buff[0]].heap_pos = 0;
    minHeapifyDOWN(H, 0);
  }

  return min;
}

Heap *createHeap(int capacity) {
  Heap *H = new Heap;
  H->buff = new int[capacity];
  H->capacity = capacity;
  H->size = 0;
  return H;
}

void deleteHeap(Heap *H) {
  delete[] H->buff;
  delete H;
}

////////////////////////////////////////////////////
/// Shortest path (Dijkstra - Bellman-Ford)
////////////////////////////////////////////////////

void initializeSingleSource(int s) {
  for (int i = 0; i < G.size; ++i) {
    G.V[i].d = INFINITY;
    G.V[i].pi = nullptr;
  }
  G.V[s].d = 0;
}

bool relax(int u, int v, float w) {
  if (G.V[v].d > G.V[u].d + w) {
    G.V[v].d = G.V[u].d + w;
    G.V[v].pi = &G.V[u];
    return true;
  }
  return false;
}

void dijkstra(int s) {
  initializeSingleSource(s);

  Heap *Q = createHeap(G.size);

  for (int i = 0; i < G.size; ++i)
    heapInsert(Q, i);

  graphPrint();

  while (Q->size != 0) {
    int u = heapRemoveMin(Q);

    adjacent_node *adjacent = G.E[u].head;
    while (adjacent != nullptr) {
      int v = adjacent->vertex->index;

      /* i vertici già in S hanno distanza definitiva: li salto */
      if (G.V[v].heap_pos != -1 && relax(u, v, adjacent->weight))
        decreaseKey(Q, v);

      adjacent = adjacent->next;
    }

    graphPrint();
  }

  deleteHeap(Q);
}

bool bellman_ford(int s) {
  initializeSingleSource(s);

  graphPrint();

  for (int k = 0; k < G.size - 1; ++k) {
    for (int i = 0; i < G.size; ++i) {
      adjacent_node *adjacent = G.E[i].head;

      while (adjacent != nullptr) {
        int u = G.V[i].index;
        int v = adjacent->vertex->index;
        float w = adjacent->weight;

        relax(u, v, w);

        adjacent = adjacent->next;
      }
    }
    graphPrint();
  }

  for (int i = 0; i < G.size; ++i) {
    adjacent_node *adjacent = G.E[i].head;

    while (adjacent != nullptr) {
      int u = G.V[i].index;
      int v = adjacent->vertex->index;
      float w = adjacent->weight;

      if (G.V[v].d > G.V[u].d + w)
        return false;

      adjacent = adjacent->next;
    }
  }

  return true;
}

////////////////////////////////////////////////////
/// MAIN (AI Generated Claude Opus 5.5 High)
////////////////////////////////////////////////////

int main(void) {
  /* costruisce il grafo `G` con `n_nodi` nodi da una tabella di archi,
   * ogni riga è { da, a, peso } */
  auto buildGraph = [](int n_nodi, int archi[][3], int n_archi) {
    G.size = n_nodi;
    G.V = createVertex();
    G.E = createEdge();

    for (int i = 0; i < n_archi; ++i) {
      int u = archi[i][0];

      adjacent_node *adjacent = new adjacent_node;
      adjacent->vertex = &G.V[archi[i][1]];
      adjacent->weight = archi[i][2];
      adjacent->next = G.E[u].head;
      G.E[u].head = adjacent;
    }
  };

  auto printDistances = [](void) {
    for (int v = 0; v < G.size; ++v)
      cout << "  nodo " << v << ": d = " << G.V[v].d << endl;
  };

  bool ok;

  /* 1) pesi positivi: i cammini diretti non sono mai i migliori */
  int archi_positivi[][3] = {
      {0, 1, 10}, {0, 2, 3}, {2, 1, 4},  {1, 3, 2},
      {2, 3, 8},  {3, 4, 5}, {2, 4, 20},
  };
  buildGraph(5, archi_positivi, 7);

  dotOpen("dijkstra.dot");
  dijkstra(0);
  dotClose();

  cout << "1) Dijkstra, pesi positivi (attese: 0 7 3 9 14)" << endl;
  printDistances();

  bellman_ford(0);
  cout << "   Bellman-Ford sullo stesso grafo (attese: 0 7 3 9 14)" << endl;
  printDistances();

  deleteGraph();

  /* 2) un arco negativo (2 -> 1), nessun ciclo negativo */
  int archi_negativi[][3] = {
      {0, 1, 4},
      {0, 2, 5},
      {2, 1, -3},
      {1, 3, 2},
  };
  buildGraph(4, archi_negativi, 4);

  dotOpen("bellman_ford_arco_negativo.dot");
  ok = bellman_ford(0);
  dotClose();

  cout << endl << "2) Bellman-Ford, arco negativo (attese: 0 2 5 4)" << endl;
  cout << "  ciclo negativo: " << (ok ? "no" : "si") << endl;
  printDistances();

  /* stesso grafo con Dijkstra: chiude il nodo 1 con d = 4 prima di
   * scoprire il cammino 0 -> 2 -> 1 di costo 2, quindi sbaglia */
  dijkstra(0);
  cout << "  Dijkstra sullo stesso grafo (sbagliate: 0 4 5 6)" << endl;
  printDistances();

  deleteGraph();

  /* 3) ciclo 1 -> 2 -> 3 -> 1 con archi tutti negativi */
  int archi_ciclo[][3] = {
      {0, 1, 1},
      {1, 2, -1},
      {2, 3, -2},
      {3, 1, -3},
  };
  buildGraph(4, archi_ciclo, 4);

  dotOpen("bellman_ford_ciclo_negativo.dot");
  ok = bellman_ford(0);
  dotClose();

  cout << endl << "3) Bellman-Ford, ciclo negativo (atteso: si)" << endl;
  cout << "  ciclo negativo: " << (ok ? "no" : "si") << endl;

  deleteGraph();
  return 0;
}
