/*
  @author:
    - Gregorio Maria Vallé - 375889
*/

#include <fstream>
#include <iostream>

using namespace std;

#define INFINITY 1000000

////////////////////////////////////////////////////
/// Definizione della struttura dati lista
////////////////////////////////////////////////////

enum class color_node : short { WHITE, GRAY, BLACK };

struct node {
  int index;
  int val;
  color_node color;
};

struct adjacent_node {
  node *vertex;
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

node *createVertex(int n) {
  node *vertex = new node[n];

  for (int i = 0; i < n; ++i) {
    vertex[i].index = i;
    vertex[i].val = 2 * i;
    vertex[i].color = color_node::WHITE;
  }

  return vertex;
}

list *createEdge(int n) {
  list *arches = new list[n];

  for (int i = 0; i < n; ++i)
    arches[i].head = nullptr;

  return arches;
}

void deleteAdjacement(adjacent_node *cursor) {
  while (cursor != nullptr) {
    adjacent_node *copy = cursor;
    cursor = cursor->next;
    delete copy;
  }
}

void deleteEdges(void) {
  for (int i = 0; i < G.size; ++i)
    deleteAdjacement(G.E[i].head);
  delete[] G.E;
}

void deleteNodes(void) { delete[] G.V; }

void link_vertex_with_successor(int v) {
  adjacent_node *adjacent = new adjacent_node;

  adjacent->vertex = &G.V[(v + 1) % G.size];
  adjacent->next = G.E[v].head;

  G.E[v].head = adjacent;
}

int main(int argc, char **argv) {
  cout << "hello world!" << endl;
  return 0;
}
