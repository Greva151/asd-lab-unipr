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
/// Definizione della struttura dati lista
////////////////////////////////////////////////////

struct node {
  int index;
  int val;
  float d;
  node *pi;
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

ofstream output_graph;
Graph G;

////////////////////////////////////////////////////
/// Funzioni Strutturali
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

  throw std::runtime_error(
      "function `float w(int u, int v)`: non ha trovato l'arco tra `u` e `v`");
}

void relax(int u, int v) {
  if (G.V[v].d > G.V[u].d + w(u, v)) {
    G.V[v].d = G.V[u].d + w(u, v);
    G.V[v].pi = &G.V[u];
  }
}

void shortestPath(int s) { initializeSingleSource(s); }

int main(int argc, char **argv) {
  cout << "hello world!" << endl;
  return 0;
}
