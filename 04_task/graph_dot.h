/*
  @author:
    - Gregorio Maria Vallé - 375889
    - Claude Opus 5.5 High

  Stampa del grafo in formato dot (graphviz), sul modello del file del prof.
  Va incluso in task.cpp DOPO la definizione di `Graph G;`.

  Ogni chiamata a graphPrint() disegna una "fotografia" del grafo nello stato
  attuale: nello stesso file .dot finiscono tutti i passi, uno accanto
  all'altro.

  Per creare il pdf:  neato graph.dot -Tpdf -o graph.pdf
*/

#include <cmath>
#include <fstream>
#include <iostream>

using namespace std;

ofstream output_graph;
int n_operazione = 0; /* contatore dei passi, rende unici i nomi dei nodi */

/* apre il file e scrive l'intestazione del grafo */
void dotOpen(const char *filename) {
  output_graph.open(filename);
  output_graph << "digraph g" << endl;
  output_graph << "{ " << endl;
  output_graph << "node [shape=none]" << endl;
  output_graph << "rankdir=\"LR\"" << endl;
  output_graph << "overlap=false" << endl;
}

/* chiude il grafo e il file */
void dotClose(void) {
  output_graph << "}" << endl;
  output_graph.close();
  cout << "File graph.dot scritto" << endl
       << "Creare il grafo con: neato graph.dot -Tpdf -o graph.pdf" << endl;
}

/* disegna il nodo `n` e i suoi archi uscenti */
void nodePrint(int n) {
  /* distanza massima (escluso infinito), serve per il colore */
  float max_d = 0;
  for (int i = 0; i < G.size; ++i)
    if (!isinf(G.V[i].d) && G.V[i].d > max_d)
      max_d = G.V[i].d;

  output_graph << "node_" << n << "_" << n_operazione << endl;
  output_graph << "[ shape = oval; ";

  /* bordo spesso = nodo già estratto dallo heap, cioè in S */
  if (G.V[n].heap_pos == -1)
    output_graph << "penwidth = 4; ";

  /* grigio più scuro = più vicino alla sorgente, bianco = irraggiungibile */
  float col = 1;
  if (!isinf(G.V[n].d) && max_d > 0)
    col = 0.4 + 0.5 * G.V[n].d / max_d;
  else if (!isinf(G.V[n].d))
    col = 0.4;
  output_graph << "fillcolor = \"0.0 0.0 " << col << "\"; style=filled; ";

  if (isinf(G.V[n].d))
    output_graph << "label = \"Idx: " << n << ", dist: INF\" ];" << endl;
  else
    output_graph << "label = \"Idx: " << n << ", dist: " << G.V[n].d << "\" ];"
                 << endl;

  /* archi uscenti: quello che fa parte del cammino minimo (pi) è blu */
  adjacent_node *adjacent = G.E[n].head;
  while (adjacent != nullptr) {
    int v = adjacent->vertex->index;

    output_graph << "node_" << n << "_" << n_operazione << " -> ";
    output_graph << "node_" << v << "_" << n_operazione << " [ label=\""
                 << adjacent->weight
                 << "\", len=" << 1.5 + adjacent->weight / 10;

    if (G.V[v].pi == &G.V[n])
      output_graph << ", color=blue, penwidth=5";

    output_graph << " ]" << endl;
    adjacent = adjacent->next;
  }
}

/* disegna tutto il grafo e passa al passo successivo */
void graphPrint(void) {
  for (int i = 0; i < G.size; ++i)
    nodePrint(i);
  n_operazione++;
}
