/*
@author:
  - Gregorio Maria Vallé - 375889
*/

#include <ios>
#include <iostream>

using namespace std;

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

node *V; // elenco dei nodi del grafo
list *E; // elenco delle liste di adiacenza
int n_nodi;

////////////////////////////////////////////////////
// Funzioni strutturali
////////////////////////////////////////////////////

node *createVertex(int n) {
  node *vertex = new node[n];

  for (int i = 0; i < n; i++) {
    vertex[i].index = i;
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
  adjacent_node *adjacent = new adjacent_node;

  adjacent->vertex = &V[(v + 1) % n_nodi];
  adjacent->next = E[v].head;

  E[v].head = adjacent;
}

////////////////////////////////////////////////////
// DFS (Depth-First Search)
////////////////////////////////////////////////////

bool dfs(int index) {
  cout << "DFS: nodo = " << index
       << " visitato = " << static_cast<int>(V[index].color) << endl;

  if (V[index].color == color_node::GRAY)
    return true; // nodo grigio: ciclo!
  if (V[index].color == color_node::BLACK)
    return false; // nodo nero: altro percorso

  V[index].color = color_node::GRAY;

  bool cycle_found = false;
  adjacent_node *elem = E[index].head;

  while (elem != nullptr) {
    int adjacent_index = elem->vertex->index;

    if (dfs(adjacent_index))
      cycle_found = true;

    elem = elem->next;
  }

  V[index].color = color_node::BLACK; // abbandono il nodo: lo coloro di nero
  return cycle_found;
}

void print_edge_graph(int i) {
  adjacent_node *cursor = E[i].head;
  cout << "Lista nodo: " << V[i].index << " ---> ";

  while (cursor != nullptr) {
    cout << cursor->vertex->index << " ---> ";
    cursor = cursor->next;
  };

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

  bool is_cycle = dfs(0);
  cout << "Ciclo presente: " << boolalpha << is_cycle << endl << endl;

  print_info_graph();

  deleteEdges();
  deleteNodes();

  return 0;
}
