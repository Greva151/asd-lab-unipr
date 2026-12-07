# 05 · Clustering gerarchico dei capoluoghi italiani

A partire dalle distanze in linea d'aria tra i 107 capoluoghi di provincia italiani (grafo completo, 5671 archi), il programma costruisce il **Minimum Spanning Tree con l'algoritmo di Kruskal** e lo usa per il clustering gerarchico.

## Approccio

- **Kruskal**: ordina gli archi per peso (quicksort) e li aggiunge in ordine crescente, scartando quelli che chiuderebbero un ciclo.
- **Union-find**: gli insiemi disgiunti usano *union by rank* e *path compression*, quindi ogni operazione costa in pratica tempo costante (α(n) ammortizzato).
- **Clustering**: Kruskal aggiunge gli archi dal più corto al più lungo, quindi gli **ultimi archi aggiunti** sono quelli che collegano i gruppi di città più lontani tra loro. Togliendo gli ultimi K − 1 archi, l'albero si spezza in K cluster.

## Risultato (K = 3)

```
MST: 106 archi, lunghezza totale 5008.9 km

Ultimi 2 archi aggiunti (dal più lungo):
  Grosseto - Nuoro: 309.5 km
  Cosenza - Potenza: 154 km

Cluster 1 (14 città): Sicilia e Calabria
Cluster 2 (88 città): penisola
Cluster 3 (5 città):  Sardegna
```

Lo spanning tree viene esportato in `mst.dot`: ogni città è colorata in base al suo cluster e gli archi tagliati sono rossi e tratteggiati.

## Esecuzione

```bash
g++ -std=c++17 task.cpp -o task
./task
neato mst.dot -Tpdf -o mst.pdf
```
