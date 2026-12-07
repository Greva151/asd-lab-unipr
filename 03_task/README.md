# 03 · Value-sequence path search

Every node of a directed graph (stored as adjacency lists) holds an integer value. Given a sequence of integers, the program checks whether there is a **path** whose nodes contain exactly that sequence, in order.

## Approach

- **Starting points**: the search starts from every node whose value equals the first element of the sequence.
- **DFS with backtracking**: from a node, the search only moves to neighbors holding the next value of the sequence. A branch is dropped as soon as a value does not match.
- **Simple paths**: the nodes of the path being built are marked (GRAY), so the same node is never used twice. When backtracking the mark is removed, because the node may be needed by another path.

The program also includes the original DFS with cycle detection, visualized step by step in Graphviz (gray nodes = being visited, black = finished, highlighted edge = edge being traversed).

## Running

```bash
g++ -std=c++17 task.cpp -o task
./task
```

The program runs the DFS (writing `graph.dot`), a few built-in tests, and then reads a sequence from standard input:

```
Lunghezza sequenza: 3
Inserisci la sequenza: 12 0 2
Cammino presente: true
```

To see the visit: `dot graph.dot -Tpdf -o graph.pdf`.

The project extends the DFS code provided during the course.
