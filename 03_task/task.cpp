/*
@author:
  - Gregorio Maria Vallé - 375889
*/

//#include <iostream>

//using namespace std;

struct node {
  int val;
  short color;
};

// color:
// 0 = bianco, non visitato
// 1 = grigio, visita in corsa
// 2 = nero, visita terminata

struct adjacent_node {
  node *vertex;
  adjacent_node *next; 
}; 

struct list {
  adjacent_node *head; 
}; 

node *V; //elenco dei nodi del grafo
list *E; //elenco delle liste di adiacenza
int n_nodi; 

////////////////////////////////////////////////////
// Funzioni strutturali
////////////////////////////////////////////////////

node *createVertex(int n) {
  node *vertex = new node[n];
  
  for(int i = 0; i < n; i++) {
    vertex[i].val = 2 * i;
    vertex[i].color = 0; // 0 = bianco, non visitato  
  }
  
  return vertex; 
}

list *createEdge(int n) {
  list *arches = new list[n];

  for(int i = 0; i < n; i++)
    arches[i].head = nullptr; 
  
  return arches; 
}

void link_vertex_with_successor(int v) {
  adjacent_node *cursor = E[v].head; 
    
  adjacent_node *adjacent = new adjacent_node;
  adjacent->vertex = &V[(v + 1) % n_nodi];
  adjacent->next = nullptr;

  if(cursor != nullptr) {
      while (cursor->next != nullptr)
        cursor = cursor->next;
      cursor->next = adjacent; 
  } else E[v].head = adjacent;
}

// -verbose -pdf -n_node X 
int main(int argc, char *argv[]) {
  n_nodi = 7;
  V = createVertex(n_nodi);
  E = createEdge(n_nodi); 

  for(int i = 0; i < n_nodi; i++)
    link_vertex_with_successor(i); 
  
  return 0; 
}
