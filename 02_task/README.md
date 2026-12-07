# 02 · Binary tree algorithms

Five operations on a pointer-based binary tree (`left`, `right`, `parent`):

| Operation | Description | Complexity |
|---|---|---|
| `flip` | swaps the left and right subtrees of every node | O(n) |
| `depth` / `height` | depth (in edges) and height of every node | O(n) per node |
| `isBalanced` | for every node, the heights of its subtrees differ by at most 1; the visit stops at the first unbalanced subtree | **O(n)** |
| `isComplete` | gives each node the index it would have in an array (children `2i+1`, `2i+2`) and checks that no index exceeds the number of nodes | O(n) |
| `lowestCommonAncestor` | given two values, returns the deepest node that contains both in its subtree | O(n²) worst case |

For every operation the tree is exported to Graphviz and rendered to PDF (before and after, for the flip).

## Running

Graphviz (`dot`) is needed to generate the PDFs in `graph/`.

```bash
g++ -std=c++17 task.cpp -o task
./task -1    # flip
./task -2    # depth and height
./task -3    # balance check
./task -4    # completeness check
./task -5    # lowest common ancestor of two random nodes
```

Options can be combined, for example `./task -1 -3 -5`.
