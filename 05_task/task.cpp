/*
  @author:
    - Gregorio Maria Vallé - 375889
*/

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#define NO_EDGES 0.0f

using namespace std;

/////////////////////////////////////////////////////////////////////
/// Definizione della struttura dati GRAPH
/////////////////////////////////////////////////////////////////////

struct Graph {
  int n;
  float **edges;
};

/* mi serve per ordinare gli archi in ordine monotono crescente
 * rispetto al peso*/
struct Edge {
  int u;
  int v;
  float weight;
};

/////////////////////////////////////////////////////////////////////
/// Definizione della struttura dati Foreste di insiemi disgiunti
/////////////////////////////////////////////////////////////////////

struct Node {
  int value;
  Node *father;
  int rank;
};

/////////////////////////////////////////////////////////////////////
/// Funzioni strutturali per le Foreste di insiemi disgiunti
/////////////////////////////////////////////////////////////////////

Node *makeSet(int value) {
  Node *node = new Node;

  node->value = value;
  node->father = node;
  node->rank = 0;

  return node;
}

/* è un metodo a doppio passaggio: durante la ricorsione,
 * effettua un passaggio lungo il percorso di ricerca per
 * trovare la radice e, quando la ricorsione termina, effettua
 * un secondo passaggio lungo il percorso di ricerca per aggiornare
 * ogni nodo, in modo che punti direttamente alla radice */
Node *findSet(Node *x) {
  if (x != x->father)
    x->father = findSet(x->father);
  return x->father;
}

/* l'operazione di UNION ha due casi, a seconda che le radici
 * abbiano lo stesso rango oppure no. Se lo hanno diverso, la
 * radice di rango maggiore diventa il padre di quella di rango
 * minore, ma i loro ranghi restano inalterati. Se, invece le
 * radici hanno lo stesso rango, trasformiamo arbitrariamente
 * una delle radici nel padre dell'altra e ne incrementiamo il
 * rango */
void link(Node *x, Node *y) {
  if (x->rank > y->rank)
    y->father = x;
  else {
    x->father = y;

    if (x->rank == y->rank)
      y->rank++;
  }
}

void unionSets(Node *x, Node *y) { link(findSet(x), findSet(y)); }

////////////////////////////////////////////////////
/// Funzioni strutturali per il GRAPH
////////////////////////////////////////////////////

float **createAdjacencyMatrix(int n) {
  float **matrix = new float *[n];

  for (int i = 0; i < n; ++i) {
    matrix[i] = new float[n];
    for (int j = 0; j < n; ++j)
      matrix[i][j] = NO_EDGES;
  }

  return matrix;
}

void deleteAdjacencyMatrix(float **matrix, int n) {
  for (int i = 0; i < n; ++i)
    delete[] matrix[i];
  delete[] matrix;
}

////////////////////////////////////////////////////
/// Quick-Sort
////////////////////////////////////////////////////

/* utilizzo Quick-Sort per ordinare la lista di tutti gli
 * archi di G.E */

void swap(Edge *A, Edge *B) {
  Edge tmp = *A;
  *A = *B;
  *B = tmp;
}

int partition(Edge *A, int p, int r) {
  float pivot = A[r].weight;
  int i = p - 1;

  for (int j = p; j <= r - 1; ++j)
    if (A[j].weight < pivot) {
      ++i;
      swap(&A[i], &A[j]);
    }

  swap(&A[i + 1], &A[r]);

  return i + 1;
}

void quickSort(Edge *A, int p, int r) {
  if (p < r) {
    int q = partition(A, p, r);
    quickSort(A, p, q - 1);
    quickSort(A, q + 1, r);
  }
}

////////////////////////////////////////////////////
/// MST-Kruskal
////////////////////////////////////////////////////

/* ricordarsi di deallocare il GRAPH restituito */
Graph *MSTKruskal(const Graph &G) {
  Graph *mst = new Graph;
  Node **sets = new Node *[G.n];
  int nEdges = (G.n * G.n) / 2;
  Edge *edges = new Edge[nEdges];

  mst->edges = createAdjacencyMatrix(G.n);
  mst->n = G.n;

  for (int i = 0; i < G.n; ++i)
    sets[i] = makeSet(i);

  int y = 0;
  for (int q = G.n; q >= 0; --q)
    for (int i = G.n - q; i >= 0; --i) {
      edges[y].u = q;
      edges[y].v = i;
      edges[y].weight = G.edges[q][i];
      ++y;
    }

  quickSort(edges, 0, nEdges - 1);

  for (int i = 0; i < nEdges; i++) {
    int u = edges[i].u;
    int v = edges[i].v;
    if (findSet(sets[u]) != findSet(sets[v])) {
      mst->edges[u][v] = edges[i].weight;
      unionSets(sets[u], sets[v]);
    }
  }

  for (int i = 0; i < G.n; ++i)
    delete sets[i];
  delete[] sets;

  delete[] edges;

  return mst;
}

////////////////////////////////////////////////////
/// lettura da file
////////////////////////////////////////////////////

void loadGraph(const char *filename, Graph &G) {
  ifstream file(filename);

  if (!file) {
    cerr << "Error: apertura file" << endl;
    return;
  }

  /* salta l'intestazione */
  string line;
  getline(file, line);

  while (getline(file, line)) {
    stringstream ss(line);
    string field;

    int origine_id = 0;
    int destinazione_id = 0;
    float km = NO_EDGES;

    getline(ss, field, ',');
    origine_id = stoi(field);

    getline(ss, field, ',');
    destinazione_id = stoi(field);

    /* salta origine_capoluogo */
    getline(ss, field, ',');

    /* salta destinazione_capoluogo */
    getline(ss, field, ',');

    /* distanza km */
    getline(ss, field, ',');
    km = stof(field);

    G.edges[origine_id][destinazione_id] = km;
    G.edges[destinazione_id][origine_id] = km;
  }
}

////////////////////////////////////////////////////
/// MAIN
////////////////////////////////////////////////////

int main(void) {
  const char *filename = "distanze_linea_aria_capoluoghi_con_id.csv";

  Graph G;
  /* numero di capoluoghi */
  G.n = 107;
  G.edges = createAdjacencyMatrix(G.n);

  cout << "Distanza 1 -> 2: " << G.edges[1][2] << "km" << endl;

  deleteAdjacencyMatrix(G.edges, G.n);

  return 0;
}
