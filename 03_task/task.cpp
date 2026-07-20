/*
@author:
  - Gregorio Maria Vallé - 375889
*/

#include <fstream>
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

void deleteEdges(void) {
  for (int i = 0; i < n_nodi; i++)
    deleteAdjacent(E[i].head);
  delete[] E;
}

void deleteNodes(void) { delete[] V; }

void link_vertex_with_successor(int v) {
  adjacent_node *adjacent = new adjacent_node;

  adjacent->vertex = &V[(v + 1) % n_nodi];
  adjacent->next = E[v].head;

  E[v].head = adjacent;
}

void createGraph(int n) {
  n_nodi = n;

  V = createVertex(n_nodi);
  E = createEdge(n_nodi);

  for (int i = 0; i < n; i++)
    link_vertex_with_successor(i);
}

void deleteGraph(void) {
  deleteEdges();
  deleteNodes();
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

  while (elem != nullptr) { /// disegno arco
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

void reset_colors(void) {
  for (int i = 0; i < n_nodi; i++)
    V[i].color = color_node::WHITE;
}

bool check_path_from(int index, const int *sequence, int length, int position) {
  if (V[index].color == color_node::GRAY)
    return false;
  if (V[index].val != sequence[position])
    return false;

  if (position == length - 1)
    return true;

  V[index].color = color_node::GRAY;

  adjacent_node *elem = E[index].head;

  while (elem != nullptr) {
    int adjacent_index = elem->vertex->index;

    if (check_path_from(adjacent_index, sequence, length, position + 1)) {
      V[index].color = color_node::WHITE;
      return true;
    }

    elem = elem->next;
  }

  V[index].color = color_node::WHITE;
  return false;
}

bool check_path(const int *sequence, int length) {
  if (length <= 0)
    return true;

  reset_colors();

  for (int i = 0; i < n_nodi; i++)
    if (V[i].val == sequence[0] && check_path_from(i, sequence, length, 0)) {
      reset_colors();
      return true;
    }

  reset_colors();
  return false;
}

void test() {
  int sequence1[] = {0, 2, 4, 6};
  int sequence2[] = {4, 6, 8};
  int sequence3[] = {4, 8};
  int sequence4[] = {12, 0, 2};

  cout << boolalpha;

  cout << "0 2 4 6: " << check_path(sequence1, 4) << endl;

  cout << "4 6 8: " << check_path(sequence2, 3) << endl;

  cout << "4 8: " << check_path(sequence3, 2) << endl;

  cout << "12 0 2: " << check_path(sequence4, 3) << endl;
}

////////////////////////////////////////////////////
// MAIN
////////////////////////////////////////////////////

int main(void) {
  createGraph(7);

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

  reset_colors();

  test();

  reset_colors();

  int length;

  cout << "Lunghezza sequenza: ";
  cin >> length;

  int *sequence = new int[length];

  cout << "Inserisci la sequenza: ";

  for (int i = 0; i < length; i++)
    cin >> sequence[i];

  bool found = check_path(sequence, length);

  cout << "Cammino presente: " << boolalpha << found << endl;

  delete[] sequence;

  deleteGraph();

  return 0;
}
