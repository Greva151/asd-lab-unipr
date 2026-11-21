/*
  @author:
    - Gregorio Maria Vallé - 375889

  Clustering gerarchico con l'MST di Kruskal: stampa a terminale dei cluster
  e file dot con lo spanning tree.

  Idea: Kruskal aggiunge gli archi in ordine crescente di peso, quindi gli
  ultimi archi aggiunti all'MST sono i più lunghi. Togliendo gli ultimi
  K - 1 archi l'albero si spezza in K componenti: sono i K cluster di città
  più distanti tra loro.

  Va incluso in task.cpp DOPO Graph, Edge, gli insiemi disgiunti e quickSort.

  Per creare l'immagine:  neato mst.dot -Tpdf -o mst.pdf
*/

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

/* legge i nomi dei capoluoghi dal CSV: names[id - 1] = nome */
void loadNames(const char *filename, string *names, int n) {
  ifstream file(filename);

  if (!file) {
    cerr << "Error: apertura file" << endl;
    return;
  }

  string line;
  getline(file, line); /* salta l'intestazione */

  while (getline(file, line)) {
    stringstream ss(line);
    string origine_id, destinazione_id, origine, destinazione;

    getline(ss, origine_id, ',');
    getline(ss, destinazione_id, ',');
    getline(ss, origine, ',');
    getline(ss, destinazione, ',');

    int u = stoi(origine_id) - 1;
    int v = stoi(destinazione_id) - 1;

    if (u >= 0 && u < n)
      names[u] = origine;
    if (v >= 0 && v < n)
      names[v] = destinazione;
  }
}

/* raccoglie gli archi dell'MST in ordine crescente di peso, cioè nello
 * stesso ordine in cui li ha aggiunti Kruskal. Restituisce quanti sono */
int mstEdges(const Graph &mst, Edge *edges) {
  int count = 0;

  for (int i = 0; i < mst.n; ++i)
    for (int j = i + 1; j < mst.n; ++j)
      if (mst.edges[i][j] != NO_EDGES) {
        edges[count].u = i;
        edges[count].v = j;
        edges[count].weight = mst.edges[i][j];
        ++count;
      }

  quickSort(edges, 0, count - 1);
  return count;
}

/* cluster[i] = indice (da 0 a k - 1) del cluster della città i.
 * Unisce gli estremi di tutti gli archi dell'MST tranne gli ultimi k - 1 */
void computeClusters(const Graph &mst, Edge *edges, int count, int k,
                     int *cluster) {
  Node **sets = new Node *[mst.n];
  for (int i = 0; i < mst.n; ++i)
    sets[i] = makeSet(i);

  for (int i = 0; i < count - (k - 1); ++i)
    unionSets(sets[edges[i].u], sets[edges[i].v]);

  /* numero i cluster nell'ordine in cui compaiono le loro radici */
  Node **roots = new Node *[k];
  int found = 0;

  for (int i = 0; i < mst.n; ++i) {
    Node *root = findSet(sets[i]);

    int c = 0;
    while (c < found && roots[c] != root)
      ++c;
    if (c == found)
      roots[found++] = root;

    cluster[i] = c;
  }

  delete[] roots;
  for (int i = 0; i < mst.n; ++i)
    delete sets[i];
  delete[] sets;
}

/* stampa a terminale gli ultimi k - 1 archi e le città di ogni cluster */
void printClusters(const Graph &mst, string *names, int k) {
  Edge *edges = new Edge[mst.n];
  int count = mstEdges(mst, edges);

  float total = 0;
  for (int i = 0; i < count; ++i)
    total += edges[i].weight;

  cout << "MST: " << count << " archi, lunghezza totale " << total << " km"
       << endl
       << endl;

  cout << "Ultimi " << k - 1 << " archi aggiunti (dal più lungo):" << endl;
  for (int i = count - 1; i >= count - (k - 1); --i)
    cout << "  " << names[edges[i].u] << " - " << names[edges[i].v] << ": "
         << edges[i].weight << " km" << endl;

  int *cluster = new int[mst.n];
  computeClusters(mst, edges, count, k, cluster);

  for (int c = 0; c < k; ++c) {
    int size = 0;
    for (int i = 0; i < mst.n; ++i)
      if (cluster[i] == c)
        ++size;

    cout << endl << "Cluster " << c + 1 << " (" << size << " città):" << endl;
    /* separo con la virgola: alcuni nomi contengono spazi */
    bool first = true;
    cout << "  ";
    for (int i = 0; i < mst.n; ++i)
      if (cluster[i] == c) {
        cout << (first ? "" : ", ") << names[i];
        first = false;
      }
    cout << endl;
  }

  delete[] cluster;
  delete[] edges;
}

/* scrive lo spanning tree in formato dot: ogni città è colorata in base
 * al suo cluster, gli ultimi k - 1 archi sono rossi e tratteggiati */
void dotClusters(const char *filename, const Graph &mst, string *names, int k) {
  const char *colors[] = {"lightblue", "palegreen", "lightsalmon", "khaki",
                          "plum",      "lightcyan", "pink",        "wheat"};
  const int n_colors = 8;

  Edge *edges = new Edge[mst.n];
  int count = mstEdges(mst, edges);

  int *cluster = new int[mst.n];
  computeClusters(mst, edges, count, k, cluster);

  ofstream out(filename);
  out << "graph mst {" << endl;
  out << "  overlap=false;" << endl;
  out << "  node [style=filled, fontsize=10];" << endl;

  for (int i = 0; i < mst.n; ++i)
    out << "  n" << i << " [label=\"" << names[i] << "\", fillcolor=\""
        << colors[cluster[i] % n_colors] << "\"];" << endl;

  for (int i = 0; i < count; ++i) {
    out << "  n" << edges[i].u << " -- n" << edges[i].v << " [label=\""
        << edges[i].weight << "\", len=" << edges[i].weight / 40;

    /* gli ultimi k - 1 archi aggiunti: quelli che separano i cluster */
    if (i >= count - (k - 1))
      out << ", color=red, fontcolor=red, penwidth=3, style=dashed";

    out << "];" << endl;
  }

  out << "}" << endl;
  out.close();

  cout << endl
       << "File " << filename << " scritto" << endl
       << "Creare il grafo con: neato " << filename << " -Tpdf -o mst.pdf"
       << endl;

  delete[] cluster;
  delete[] edges;
}
