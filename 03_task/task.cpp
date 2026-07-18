/*
@author:
  - Gregorio Maria Vallé - 375889
*/

#include <iostream>

using namespace std;

enum class color_node { WHITE, GRAY, BLACK };

struct node {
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

node *V; // elenco dei nodi del grafo
list *E; // elenco delle liste di adiacenza
int n_nodi;

////////////////////////////////////////////////////
// Funzioni strutturali
////////////////////////////////////////////////////

node *createVertex(int n) {
  node *vertex = new node[n];

  for (int i = 0; i < n; i++) {
    vertex[i].val = 2 * i;
    vertex[i].color = color_node::WHITE; // non visitato
  }

  return vertex;
}

list *createEdge(int n) {
  list *arches = new list[n];

  for (int i = 0; i < n; i++)
    arches[i].head = nullptr;

  return arches;
}

void deleteAdjacent(adjacent_node *cursor) {
  while (cursor != nullptr) {
    adjacent_node *copy = cursor;
    cursor = cursor->next;
    delete copy;
  }
}

void deleteEdges() {
  for (int i = 0; i < n_nodi; i++)
    deleteAdjacent(E[i].head);
  delete[] E;
}

void deleteNodes() { delete[] V; }

void link_vertex_with_successor(int v) {
  adjacent_node *cursor = E[v].head;

  adjacent_node *adjacent = new adjacent_node;
  adjacent->vertex = &V[(v + 1) % n_nodi];
  adjacent->next = nullptr;

  if (cursor != nullptr) {
    adjacent_node *copy = cursor;
    adjacent->next = copy;
  }

  E[v].head = adjacent;
}

////////////////////////////////////////////////////
// DFS (Depth-First Search)
////////////////////////////////////////////////////

int dfs(int n) {
  cout << "DFS: nodo = " << n << " visitato = " << static_cast<int>(V[n].color)
       << endl;

  if (V[n].color == color_node::GRAY)
    return static_cast<int>(color_node::GRAY); // nodo grigio: ciclo!
  if (V[n].color == color_node::BLACK)
    return static_cast<int>(color_node::BLACK); // nodo nero: altro percorso

  V[n].color = color_node::GRAY;

  int ret = 0;
  adjacent_node *elem = E[n].head;

  while (elem != nullptr) {
    ret += dfs(elem->vertex->val / 2);
    elem = elem->next;
  }

  V[n].color = color_node::BLACK; // abbandono il nodo: lo coloro di nero
  return ret;
}

void print_edge_graph(int i) {
  adjacent_node *cursor = E[i].head;
  cout << "Lista nodo: " << V[i].val / 2 << " ---> ";

  do {
    cout << cursor->vertex->val / 2 << " ---> ";
    cursor = cursor->next;
  } while (cursor != nullptr);

  cout << "nullptr" << endl;
}

void print_info_graph(void) {
  cout << "=== Stampa Grafo ===" << endl;

  for (int i = 0; i < n_nodi; i++) {
    cout << "nodo n: " << i << ", value: " << V[i].val
         << ", color: " << static_cast<int>(V[i].color) << endl;
    print_edge_graph(i);
  }

  cout << endl;
}

// -verbose -pdf -n_node X
int main(int argc, char *argv[]) {
  n_nodi = 7;
  V = createVertex(n_nodi);
  E = createEdge(n_nodi);

  for (int i = 0; i < n_nodi; i++)
    link_vertex_with_successor(i);

  print_info_graph();

  dfs(0);

  print_info_graph();

  deleteEdges();
  deleteNodes();

  return 0;
}
