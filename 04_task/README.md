# 04 · Cammini minimi: Dijkstra con heap e Bellman-Ford

## Dijkstra con min-heap

L'estrazione del nodo a distanza minima, in origine una scansione lineare O(n), è stata sostituita da un **min-heap binario** scritto da zero. Il punto delicato è non confondere due indici diversi:

- l'**indice del nodo** nel grafo;
- la **posizione** dello stesso nodo nell'array dell'heap.

Ogni nodo tiene aggiornato il campo `heap_pos` a ogni scambio dentro l'heap. Così `decreaseKey` trova il nodo in O(1) e lo fa risalire in O(log n), e Dijkstra costa **O((V + E) log V)**. Se `heap_pos = -1`, il nodo è già stato estratto, cioè ha distanza definitiva.

## Bellman-Ford

Esegue V − 1 passate di rilassamento su tutti gli archi, poi una passata di controllo: se un arco si può ancora rilassare, nel grafo c'è un ciclo di peso negativo. Complessità **O(V · E)**.

## Esperimenti

Il `main` esegue tre esperimenti:

| Grafo | Risultato |
|---|---|
| solo pesi positivi | Dijkstra e Bellman-Ford trovano le stesse distanze |
| un arco negativo, nessun ciclo negativo | Bellman-Ford è corretto, Dijkstra sbaglia: chiude un nodo prima di scoprire il cammino più corto |
| ciclo con archi tutti negativi | Bellman-Ford rileva il ciclo negativo |

Ogni esecuzione produce un file `.dot` con un'istantanea del grafo a ogni passo: distanze correnti, nodi già estratti con il bordo spesso, archi dell'albero dei cammini minimi in blu.

## Esecuzione

```bash
g++ -std=c++17 task.cpp -o task
./task
neato dijkstra.dot -Tpdf -o dijkstra.pdf
```
