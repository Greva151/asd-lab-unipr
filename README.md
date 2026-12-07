# Algorithms and Data Structures Laboratory

Six C++ projects developed for the Algorithms and Data Structures Laboratory course (BSc in Computer Science, University of Parma, academic year 2025/2026).

All data structures (heaps, union-find, adjacency lists, dynamic arrays, dynamic programming tables) are implemented from scratch, without STL containers. Visualizations are generated in [Graphviz](https://graphviz.org/) format (`.dot`).

## Projects

| # | Project | Topics |
|---|---|---|
| 01 | [Sorting with minimal memory reads](01_task) | adaptive Shell sort, bitonic merge, memory-read analysis |
| 02 | [Binary tree algorithms](02_task) | flip, depth/height, O(n) balance check, completeness, Lowest Common Ancestor |
| 03 | [Value-sequence path search](03_task) | DFS, backtracking, cycle detection |
| 04 | [Shortest paths: Dijkstra with a heap and Bellman-Ford](04_task) | min-heap with O(log n) `decrease_key`, negative edges, negative cycles |
| 05 | [Hierarchical clustering of Italian provincial capitals](05_task) | Kruskal's MST, union-find with union by rank and path compression |
| 06 | **[Structural C++ diff with Needleman-Wunsch](06_task)** | finite-state tokenizer, dynamic programming, scoring function |

The most complete project is **06**: it compares two versions of a C++ file token by token instead of line by line, and describes the changes (renames, type changes, added or removed lines), giving priority to the structure of `{ }` blocks. The [`06_task/ricerca`](06_task/ricerca) folder collects the theory notes written during development.

Code comments and the theory notes are in Italian.

## Building

Each project is a single file and builds with any C++17 compiler:

```bash
cd 06_task
g++ -std=c++17 -Wall -Wextra -O2 task.cpp -o task
```

Instructions for running each project are in the README of its folder. Graphviz (`dot` / `neato`) is needed to turn the `.dot` files into images.

## Authors

- Gregorio Maria Vallé
- Stevan Music (co-author of project 01)

Some supporting parts (`.dot` output, some test `main` functions) were written with the help of an LLM and are marked as such in the code comments.

## License

Released under the MIT License, see [LICENSE](LICENSE).
