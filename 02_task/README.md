# 02 · Algoritmi su alberi binari

Cinque operazioni su un albero binario costruito con puntatori (`left`, `right`, `parent`):

| Operazione | Descrizione | Complessità |
|---|---|---|
| `flip` | scambia sottoalbero sinistro e destro di ogni nodo | O(n) |
| `depth` / `height` | profondità (in archi) e altezza di ogni nodo | O(n) per nodo |
| `isBalanced` | per ogni nodo le altezze dei sottoalberi differiscono al più di 1; la visita si interrompe al primo sottoalbero sbilanciato | **O(n)** |
| `isComplete` | assegna a ogni nodo l'indice che avrebbe in un array (figli `2i+1`, `2i+2`) e verifica che nessun indice superi il numero di nodi | O(n) |
| `lowestCommonAncestor` | dati due valori, restituisce il nodo più profondo che li contiene entrambi nel suo sottoalbero | O(n²) nel caso peggiore |

Per ogni operazione l'albero viene esportato in Graphviz e convertito in PDF (prima e dopo, nel caso del flip).

## Esecuzione

Serve Graphviz (`dot`) per generare i PDF in `graph/`.

```bash
g++ -std=c++17 task.cpp -o task
./task -1    # flip
./task -2    # profondità e altezza
./task -3    # bilanciamento
./task -4    # completezza
./task -5    # lowest common ancestor su due nodi casuali
```

Le opzioni si possono combinare, ad esempio `./task -1 -3 -5`.
