/*
@author:
  - Gregorio Maria Vallé - 375889
*/

#include <fstream>
#include <iostream>
#include <locale>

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

ofstream output_graph;
int n_operazione;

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

////////////////////////////////////////////////////
// PRINTS
////////////////////////////////////////////////////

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

// active_source e active_destination indicano quale arco della DFS deve essere
// evidenziato in quel preciso passaggio
void node_print(int n, int active_source = -1, int active_destination = -1) {
  output_graph << "node_" << n << "_" << n_operazione;
  output_graph << "[ shape = oval; style=filled, ";

  if (V[n].color == color_node::GRAY)
    output_graph << "fillcolor=\"#ff0000\", ";
  else if (V[n].color == color_node::BLACK)
    output_graph << "fillcolor=\"#555555\", ";
  else
    output_graph << "fillcolor=white, ";

  output_graph << "label=\"Idx: " << V[n].index << ", val: " << V[n].val
               << "\"];\n";

  adjacent_node *elem = E[n].head;

  while (elem != NULL) { /// disegno arco
    int destination = elem->vertex->index;

    output_graph << "node_" << n << "_" << n_operazione << " -> " << "node_"
                 << destination << "_" << n_operazione;

    if (n == active_source && destination == active_destination) {
      if (V[destination].color == color_node::GRAY)
        output_graph << " [color=purple, penwidth=3]";
      else
        output_graph << " [color=red, penwidth=3]";
    } else
      output_graph << " [color=gray]";

    output_graph << ";" << endl;
    elem = elem->next;
  }
}

void graph_print(int active_source = -1, int active_destination = -1) {
  output_graph << "subgraph cluster_" << n_operazione << " {" << endl;
  output_graph << "label=\"Passo " << n_operazione << "\";" << endl;
  output_graph << "color=lightgray" << endl;

  for (int i = 0; i < n_nodi; i++)
    node_print(i, active_source, active_destination);

  output_graph << "}" << endl;

  if (n_operazione > 0)
    output_graph << "node_0_" << n_operazione - 1 << " -> " << "node_0_"
                 << n_operazione << " [style=invis, weight=100];" << endl;

  n_operazione++;
}

void print_array_graph(int *A, int n, string c, int a, int l, int m, int r) {
  output_graph << c << a << " [label=<" << endl;
  output_graph << "<TABLE BORDER=\"0\" CELLBORDER=\"0\" CELLSPACING=\"0\" > "
               << endl;

  output_graph << "<TR  >";
  for (int j = 0; j < n; j++) {
    output_graph << "<TD ";
    output_graph << ">" << j << "</TD>" << endl;
  }
  output_graph << "</TR>" << endl;
  output_graph << "<TR>";

  for (int j = 0; j < n; j++) {
    output_graph << "<TD BORDER=\"1\"";
    if (j == m)
      output_graph << " bgcolor=\"#00a000\""; /// valore testato
    else if (j >= l && j <= r)
      output_graph << " bgcolor=\"#80ff80\""; /// range di competenza
    output_graph << ">" << A[j] << "</TD>" << endl;
  }

  output_graph << "</TR>" << endl;
  output_graph << "</TABLE> " << endl;
  output_graph << ">];" << endl;
}

bool print_dfs(int index) {
  if (V[index].color == color_node::GRAY)
    return true; // nodo grigio: ciclo!
  if (V[index].color == color_node::BLACK)
    return false; // nodo nero: altro percorso

  V[index].color = color_node::GRAY;

  graph_print();

  bool cycle_found = false;
  adjacent_node *elem = E[index].head;

  while (elem != nullptr) {
    int adjacent_index = elem->vertex->index;

    graph_print(index, adjacent_index);

    if (print_dfs(adjacent_index))
      cycle_found = true;

    elem = elem->next;
  }

  V[index].color = color_node::BLACK; // abbandono il nodo: lo coloro di nero
  graph_print();
  return cycle_found;
}

bool opening_dot_file(void) {
  output_graph.open("graph.dot");

  if (!output_graph) {
    cerr << "Errore: impossibile creare graph.dot" << endl;
    return false;
  }

  n_operazione = 0;

  output_graph << "digraph g {" << endl;
  output_graph << "rankdir=TB;\n";
  output_graph << "graph [fontname=\"Helvetica\"];" << endl;
  output_graph << "node [fontname=\"Helvetica\"];" << endl;
  output_graph << "edge [fontname=\"Helvetica\"];" << endl;

  return true;
}

void closure_dot_file(void) {
  output_graph << "}" << endl;
  output_graph.close();
  cout << "File graph.dot scritto correttamente" << endl;
  cout << "Per creare il PDF:" << endl
       << "dot graph.dot -Tpdf -o graph.pdf" << endl;
}

////////////////////////////////////////////////////
// TASK 03
////////////////////////////////////////////////////

bool history_dfs(int index, node *A, int &cursor) {
  if (V[index].color == color_node::GRAY)
    return true; // nodo grigio: ciclo!
  if (V[index].color == color_node::BLACK)
    return false; // nodo nero: altro percorso

  V[index].color = color_node::GRAY;

  A[cursor++] = V[index];

  bool cycle_found = false;
  adjacent_node *elem = E[index].head;

  while (elem != nullptr) {
    int adjacent_index = elem->vertex->index;

    if (history_dfs(adjacent_index, A, cursor))
      cycle_found = true;

    elem = elem->next;
  }

  V[index].color = color_node::BLACK; // abbandono il nodo: lo coloro di nero
  return cycle_found;
}

bool check_path(int *A) {
  node *path = new node[n_nodi];
  int cursor = 0;

  for (int i = 0; i < n_nodi; i++) {
    history_dfs(i, path, cursor);

    bool is_valid = true;

    for (int y = 0; y < n_nodi; y++)
      if (path[y].val != A[y])
        is_valid = false;

    if (is_valid)
      return true;
  }

  return false;
}

void test(void) {
  int *A = new int[n_nodi];
  for (int i = 0; i < n_nodi; i++)
    A[i] = i * 2;

  cout << "Lista: " << check_path(A) << endl << endl;

  delete[] A;
}

////////////////////////////////////////////////////
// MAIN
////////////////////////////////////////////////////

int main(void) {
  n_nodi = 7;

  V = createVertex(n_nodi);
  E = createEdge(n_nodi);

  for (int i = 0; i < n_nodi; i++)
    link_vertex_with_successor(i);

  print_info_graph();

  if (!opening_dot_file()) {
    deleteEdges();
    deleteNodes();
    return 1;
  }

  graph_print();

  bool is_cycle = print_dfs(0);

  closure_dot_file();

  cout << "Ciclo presente: " << boolalpha << is_cycle << endl << endl;

  print_info_graph();

  deleteEdges();
  deleteNodes();

  V = createVertex(n_nodi);
  E = createEdge(n_nodi);

  test();

  deleteEdges();
  deleteNodes();

  return 0;
}
