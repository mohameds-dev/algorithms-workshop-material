# Appendix: $(s, t)$-Cut Vertices in a DAG

## Overview

This appendix explores finding **$(s, t)$-cut vertices** (bottleneck nodes) in a Directed Acyclic Graph (DAG) with a unique source $s$ and a unique sink $t$:
1. **Problem Definition and Visual Intuition:** What an $(s, t)$-cut vertex is, why the unique source and sink matter, and walking through a concrete example.
2. **Solution 1 (Baseline, $O(V(V + E))$):** Blocking one node at a time and running DFS from $s$ to see if $t$ is still reachable, with correctness proof.
3. **Solution 2 (Optimized, $O(V + E)$):** Doing a single monotonic left-to-right sweep in topological order while tracking `farthest_node_seen`, with trace and correctness proof.
4. **Code Implementations:** Links to the standalone Python and C++20 solutions in `algorithm_implementation/dag-cut-vertices/`.

Related sessions:
- **Graph Traversal (BFS and DFS):** [Week 11, Day 2](./week11_day2__graph_traversal_bfs_dfs.md)
- **Topological Sort (Kahn's Algorithm):** [Week 12, Day 2](./week12_day2__topological_sort.md)
- **Online IDE:** [Online IDE Guide](../misc_references/online-ide.md) ([Judge0 IDE](https://ide.judge0.com/))

---

<details open>
<summary>1. Problem Statement and Example Graph</summary>

### What is an $(s, t)$-Cut Vertex?

Suppose we are given a Directed Acyclic Graph (DAG) $G = (V, E)$ with:
- a **unique source $s$** (the only vertex with in-degree 0), and
- a **unique sink $t$** (the only vertex with out-degree 0).

A vertex $v \notin \{s, t\}$ is called an **$(s, t)$-cut vertex** if **every** directed path from $s$ to $t$ passes through $v$. Equivalently, deleting $v$ makes $t$ unreachable from $s$.

![Cut Vertex in DAG with Single Source and Sink](../misc_references/images/cut_vertex_in_dag.jpeg)

> **Why the unique source and sink hint matters:** If a DAG has exactly one source $s$ and one sink $t$, then **every node lies on at least one $s \leadsto t$ path**.
> - Walking backward from any node cannot loop (the graph is a DAG) and can only stop at a node with in-degree 0, which must be $s$.
> - Walking forward from any node cannot loop and can only stop at a node with out-degree 0, which must be $t$.

---

### Example Graph

Consider the following directed edge list (with source `s` and sink `t`):

```text
s a
s b
a b
b c
b d
c e
d e
e f
e g
f t
g t
```

![Example DAG with Cut Vertices b and e](../misc_references/images/cut_vertex_example.png)

*Generated using [CS Academy Graph Editor](https://csacademy.com/app/graph_editor/).*

Looking at the diagram above, let's check which nodes are bottlenecks between `s` and `t`:
- **`a`:** If we remove `a`, we can still go `s -> b -> ... -> t`. Not a cut vertex.
- **`b`:** Both `s -> a -> b` and `s -> b` funnel into `b`. If we remove `b`, nothing past `b` can be reached from `s`. **`b` IS a cut vertex** (highlighted with a thick border).
- **`c` and `d`:** Two parallel branches between `b` and `e`. Removing `c` leaves `b -> d -> e`; removing `d` leaves `b -> c -> e`. Neither is a cut vertex.
- **`e`:** Both `c -> e` and `d -> e` funnel into `e`. If we remove `e`, neither `f`, `g`, nor `t` can be reached from `s`. **`e` IS a cut vertex** (highlighted with a thick border).
- **`f` and `g`:** Two parallel branches between `e` and `t`. Removing either leaves the other path open to `t`. Neither is a cut vertex.

So the $(s, t)$-cut vertices in this graph are **`b` and `e`**.

</details>

---

<details>
<summary>2. Solution 1 (Baseline): Repeated DFS in O(V(V + E))</summary>

### Idea

Directly test the definition: *"deleting $v$ makes $t$ unreachable from $s$."*

1. Loop over every candidate node $v \notin \{s, t\}$.
2. Remove $v$ from the graph. In code, you do not need to copy or modify the adjacency list: simply **mark $v$ as `visited` before starting**, which forces DFS (or BFS) to never use $v$.
3. Attempt to reach $t$ starting from $s$ using DFS.
4. Repeat for every node $v$, and whenever you **cannot** reach $t$, $v$ is a cut vertex.

### Tracing on the Example Graph

- **Block `a`:** DFS from `s` skips `a`, visits `s -> b -> c -> e -> f -> t`. Reaches `t` -> `a` is **not** a cut vertex.
- **Block `b`:** DFS from `s` visits `s -> a`, sees `b` is already marked `visited`, and stops. Cannot reach `t` -> **`b` IS a cut vertex**.
- **Block `c`:** DFS from `s` reaches `t` via `s -> b -> d -> e -> f -> t` -> `c` is **not** a cut vertex.
- **Block `d`:** DFS from `s` reaches `t` via `s -> b -> c -> e -> f -> t` -> `d` is **not** a cut vertex.
- **Block `e`:** DFS from `s` visits `a, b, c, d`, sees `e` is marked `visited`, and stops. Cannot reach `t` -> **`e` IS a cut vertex**.
- **Block `f` or `g`:** DFS reaches `t` through the other branch -> neither is a cut vertex.

### Pseudocode

```text
function find_cut_vertices_baseline(V, adj, s, t):
    cut_vertices = []

    for each node v in V:
        if v == s or v == t:
            continue

        visited = set()
        visited.add(v)    // mark v as visited to force DFS not to use it

        if not can_reach(s, t, adj, visited):
            cut_vertices.append(v)

    return cut_vertices
```

### Correctness Proof

- **Claim:** For any candidate vertex $v \notin \{s, t\}$, running DFS from $s$ with `visited` initialized to $\{v, s\}$ reaches $t$ **if and only if** $v$ is **not** an $(s, t)$-cut vertex (equivalently, DFS fails to reach $t$ if and only if $v$ is an $(s, t)$-cut vertex).

- **Why marking `v` as `visited` simulates deleting `v`:**
  - Because `v` is placed in `visited` before DFS starts, the search can never step onto `v` or follow any outgoing edge from `v`.
  - All other vertices $u \in V - \{v, s\}$ begin unvisited, and all edges not touching `v` remain intact.
  - Therefore, DFS visits the exact same set of vertices from $s$ as running DFS on the reduced graph $G - \{v\}$.

- **Both directions:**
  - **If DFS reaches $t$:** Following the parent/discovery chain from $s$ to $t$ produces a valid path $s \leadsto t$ in $G$ that never uses $v$. Because at least one $s \leadsto t$ path avoids $v$, $v$ is **not** an $(s, t)$-cut vertex.
  - **If DFS does not reach $t$:** Since DFS explores every vertex reachable from $s$ in a finite graph, failing to visit $t$ proves that no $s \leadsto t$ path exists in $G - \{v\}$. Thus every $s \leadsto t$ path in $G$ must pass through $v$, so $v$ **is** an $(s, t)$-cut vertex.

- **Completeness across all candidates:** Resetting `visited` and repeating this test for every $v \in V - \{s, t\}$ checks each candidate independently and returns the exact set of $(s, t)$-cut vertices.

### Complexity

- **Time:** $O(V(V + E))$. Each DFS takes $O(V + E)$, and we run it once for each of the $V - 2$ candidate vertices.
- **Space:** $O(V)$ for the `visited` array/set and DFS call stack.

</details>

---

<details>
<summary>3. Solution 2 (Optimized): Topological Sort Sweep in O(V + E)</summary>

### The Algorithm

1. **Topological Sort ($O(V + E)$):** Run topological sort (such as Kahn's algorithm) on the DAG. Because `s` is the unique source and `t` is the unique sink, this gives a sequence of visiting all nodes starting from `s` (at position `1`) and ending at `t` (at position `n`).
2. **Track `farthest_node_seen` ($O(V + E)$):**
   - Let's define `position[node]` as the position (index, 1-indexed) of a node in the topologically sorted sequence (for example, if the sequence is `[s, a, b, ...]`, then `position['s'] = 1`, `position['a'] = 2`, `position['b'] = 3`, and so on).
   - Let's define `farthest_node_seen` (initially set to `1`) as a variable that tracks the farthest position seen so far, or the **"frontier"**, on our sweep from `s` to `t`.
   - Run a `for` loop over that sequence (`i` from `1` to `n`):
     1. **Check:** Ask *"is `i == farthest_node_seen` so far?"* If yes (and the node is not `s` or `t`), it **IS** a cut vertex.
     2. **Update frontier:** Iterate over the outgoing edges of node `i`, and update `farthest_node_seen` with all of its neighbors by their index in the topological sort:
        ```text
        farthest_node_seen = max(farthest_node_seen, position[neighbor])
        ```

### Why Does This Work?

- Topological sort gives us the ordering by which we can visit all nodes through a **monotonic one-way sweep** from `s` to `t` (every edge points strictly forward to a larger index).
- `farthest_node_seen` helps us track the **"frontier"** nodes seen by all nodes processed so far.
- **If `i < farthest_node_seen`:** Other nodes earlier in the sweep have already seen further nodes down the topologically sorted sequence (beyond `i`). Therefore, we know this node `i` **can be sidetracked**, so it is **NOT** a cut vertex.
- **If `i == farthest_node_seen`:** All the swept nodes before `i` could only get as far as this node `i`. None of the previous nodes could see what is ahead of this node. That means this node **could not be sidetracked**, which makes it a **cut vertex**.

*(Notice that `i > farthest_node_seen` can never happen: since `s` is the unique source and every node lies on an `s -> t` path, every node at `i > 1` has at least one incoming edge from an earlier node, which already pushed `farthest_node_seen` to at least `i`.)*

---

### Step-by-Step Trace on the Example Graph

Running Kahn's algorithm on our example graph produces this 1-indexed topological order (note that swapping `c`/`d` or `f`/`g` gives another valid topological order and yields the exact same cut vertices):

`1: s, 2: a, 3: b, 4: c, 5: d, 6: e, 7: f, 8: g, 9: t`

Initialize `farthest_node_seen = 1`.

| Index `i` | Node | `farthest_node_seen` (before checking `i`) | Check `i == farthest_node_seen` | Outgoing edges (`neighbor -> position`) | Updated `farthest_node_seen` |
|---|---|---|---|---|---|
| `1` | `s` | `1` | `1 == 1` (source `s`, skip) | `a -> 2`, `b -> 3` | `max(1, 2, 3) = 3` |
| `2` | `a` | `3` | `2 < 3` (sidetracked, not cut) | `b -> 3` | `max(3, 3) = 3` |
| `3` | `b` | `3` | `3 == 3` -> **Cut vertex!** | `c -> 4`, `d -> 5` | `max(3, 4, 5) = 5` |
| `4` | `c` | `5` | `4 < 5` (sidetracked, not cut) | `e -> 6` | `max(5, 6) = 6` |
| `5` | `d` | `6` | `5 < 6` (sidetracked, not cut) | `e -> 6` | `max(6, 6) = 6` |
| `6` | `e` | `6` | `6 == 6` -> **Cut vertex!** | `f -> 7`, `g -> 8` | `max(6, 7, 8) = 8` |
| `7` | `f` | `8` | `7 < 8` (sidetracked, not cut) | `t -> 9` | `max(8, 9) = 9` |
| `8` | `g` | `9` | `8 < 9` (sidetracked, not cut) | `t -> 9` | `max(9, 9) = 9` |
| `9` | `t` | `9` | `9 == 9` (sink `t`, skip) | (none) | `9` |

Output: **`['b', 'e']`**.

### Correctness Proof

- **Claim:** Let $v_1, v_2, \dots, v_n$ be any valid topological order of $G$, where $v_1 = s$ and $v_n = t$. For every $i \in \{2, \dots, n - 1\}$, vertex $v_i$ is an $(s, t)$-cut vertex if and only if at the moment the loop reaches index $i$, `farthest_node_seen == i`.

- **Setup:**
  - Because $s$ is the unique source and $t$ is the unique sink, every vertex lies on some $s \leadsto t$ path, so $s$ must appear first ($v_1 = s$) and $t$ must appear last ($v_n = t$).
  - For any $i \in \{2, \dots, n - 1\}$, split the remaining vertices around $v_i$ into:
    - $L = \{v_1, \dots, v_{i-1}\}$ (contains $s$)
    - $R = \{v_{i+1}, \dots, v_n\}$ (contains $t$)
  - By the topological sort property, every directed edge $v_a \to v_b$ satisfies $a < b$.
  - When the sweep arrives at index $i$, `farthest_node_seen` equals:
    $$\max \{ b : \text{there is an edge } v_a \to v_b \text{ with } a < i \}$$
  - Since $v_i$ has at least one incoming edge from $L$, `farthest_node_seen >= i` always holds.

- **Case 1 (`i < farthest_node_seen` implies $v_i$ is NOT a cut vertex):**
  - Since `farthest_node_seen > i`, there exists at least one edge $v_a \to v_b$ with $a < i < b$ (a bridge edge jumping from $L$ straight into $R$).
  - Because every vertex lies on an $s \leadsto t$ path, there is a path $s \leadsto v_a$ (which stays inside indices $\le a < i$) and a path $v_b \leadsto t$ (which stays inside indices $\ge b > i$).
  - Joining $s \leadsto v_a \to v_b \leadsto t$ forms a valid path from $s$ to $t$ that completely avoids $v_i$. Thus $v_i$ is not a cut vertex.

- **Case 2 (`i == farthest_node_seen` implies $v_i$ IS a cut vertex):**
  - If `farthest_node_seen == i`, then no edge starting in $L$ lands at an index greater than $i$.
  - Therefore, there is no edge going directly from $L$ to $R$.
  - Any path starting at $s \in L$ and ending at $t \in R$ must eventually leave $L$; since all edges from $L$ land in $L \cup \{v_i\}$, that path is forced to enter $v_i$ before reaching $R$.
  - Hence every $s \leadsto t$ path passes through $v_i$, making $v_i$ an $(s, t)$-cut vertex.

### Complexity

- **Time:** $O(V + E)$ for topological sort plus $O(V + E)$ for the sweep (each vertex and edge is inspected once), for **$O(V + E)$ total**.
- **Space:** $O(V)$ to store the topological order, `in_degree`, and `position` lookup.

</details>

---

<details open>
<summary>4. Code Links</summary>

- [Algorithm Summary and Complexity Analysis](../algorithm_implementation/dag-cut-vertices/README.md)
- [Python Solution](../algorithm_implementation/dag-cut-vertices/solution.py)
- [C++20 Solution](../algorithm_implementation/dag-cut-vertices/solution.cpp)

</details>
