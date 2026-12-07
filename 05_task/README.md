# 05 · Hierarchical clustering of Italian provincial capitals

Starting from the straight-line distances between the 107 Italian provincial capitals (a complete graph with 5671 edges), the program builds the **Minimum Spanning Tree with Kruskal's algorithm** and uses it for hierarchical clustering.

## Approach

- **Kruskal**: sorts the edges by weight (quicksort) and adds them in increasing order, skipping those that would close a cycle.
- **Union-find**: the disjoint sets use *union by rank* and *path compression*, so each operation takes practically constant time (α(n) amortized).
- **Clustering**: Kruskal adds edges from shortest to longest, so the **last edges added** are the ones connecting the groups of cities that are farthest apart. Removing the last K − 1 edges splits the tree into K clusters.

## Result (K = 3)

```
MST: 106 archi, lunghezza totale 5008.9 km

Ultimi 2 archi aggiunti (dal più lungo):
  Grosseto - Nuoro: 309.5 km
  Cosenza - Potenza: 154 km
```

| Cluster | Cities | Area |
|---|---|---|
| 1 | 14 | Sicily and Calabria |
| 2 | 88 | mainland Italy |
| 3 | 5 | Sardinia |

The spanning tree is exported to `mst.dot`: each city is colored by cluster, and the cut edges are red and dashed.

## Running

```bash
g++ -std=c++17 task.cpp -o task
./task
neato mst.dot -Tpdf -o mst.pdf
```
