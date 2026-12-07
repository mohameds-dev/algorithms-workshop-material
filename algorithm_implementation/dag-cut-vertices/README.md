# (s, t)-Cut Vertices in a DAG

- Topics: Directed Acyclic Graphs (DAGs), DFS, Topological Sort, Cut Vertices
- Discussed: [Appendix: (s, t)-Cut Vertices in a DAG](../../weekly_material/z_appendix__cut_vertices.md)

## Overview

Given a Directed Acyclic Graph (DAG) `G = (V, E)` with a unique source `s` and a unique sink `t`, a vertex `v` (not equal to `s` or `t`) is an `(s, t)`-cut vertex if every directed path from `s` to `t` passes through `v` (equivalently, removing `v` makes `t` unreachable from `s`).

Two solutions are provided:

1. **Repeated DFS (`O(V(V + E))`):** For each candidate vertex `v`, pre-mark `v` as `visited` to block it and run DFS from `s` to check if `t` is still reachable.
2. **Topological Sort Sweep (`O(V + E)`):** Compute a topological ordering starting at `s` and ending at `t`. Record `position[node]` (the 1-indexed position of each node in the sequence) and sweep from `i = 1` to `n` while tracking `farthest_node_seen` (the frontier). Any intermediate node where `i == farthest_node_seen` cannot be sidetracked and is a cut vertex.

## Solutions

- [Python Implementation](solution.py)
- [C++20 Implementation](solution.cpp)

## Complexity Analysis

- **Repeated DFS:**
  - **Time Complexity:** `O(V(V + E))` (`O(V + E)` per DFS across `V - 2` candidate nodes).
  - **Space Complexity:** `O(V)` for the `visited` tracker and DFS stack.
- **Topological Sort Sweep:**
  - **Time Complexity:** `O(V + E)` for Kahn's topological sort plus `O(V + E)` for the single-pass sweep.
  - **Space Complexity:** `O(V)` for `in_degree`, `topo_order`, and `position`.
