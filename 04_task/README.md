# 04 · Shortest paths: Dijkstra with a heap and Bellman-Ford

## Dijkstra with a min-heap

Extracting the node with the minimum distance, originally an O(n) linear scan, has been replaced by a **binary min-heap** written from scratch. The tricky part is not mixing up two different indices:

- the **index of the node** in the graph;
- the **position** of that same node in the heap array.

Every node keeps its `heap_pos` field up to date on each swap inside the heap. This way `decreaseKey` finds the node in O(1) and sifts it up in O(log n), and Dijkstra runs in **O((V + E) log V)**. If `heap_pos = -1`, the node has already been extracted, meaning its distance is final.

## Bellman-Ford

Runs V − 1 relaxation passes over all edges, then one check pass: if an edge can still be relaxed, the graph contains a negative-weight cycle. Complexity **O(V · E)**.

## Experiments

`main` runs three experiments:

| Graph | Result |
|---|---|
| positive weights only | Dijkstra and Bellman-Ford find the same distances |
| one negative edge, no negative cycle | Bellman-Ford is correct, Dijkstra is wrong: it finalizes a node before finding the shorter path |
| cycle of all-negative edges | Bellman-Ford detects the negative cycle |

Each run produces a `.dot` file with a snapshot of the graph at every step: current distances, already extracted nodes with a thick border, shortest-path tree edges in blue.

## Running

```bash
g++ -std=c++17 task.cpp -o task
./task
neato dijkstra.dot -Tpdf -o dijkstra.pdf
```
