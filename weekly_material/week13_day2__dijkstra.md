# Week 13, Day 2 (November 19, 2026)

## Today

Today we explore **Dijkstra's Algorithm** for Single-Source Shortest Paths (SSSP):
1. **Dijkstra Fundamentals:** Greedy state expansion using a min-heap priority queue ($O((V + E) \log V)$).
2. **The Correctness Proof:** How non-negative edge weights establish the monotonic distance invariant, proved step by step via contradiction and induction.
3. **Problem 1: Shortest Routes I** ([CSES 1671](https://cses.fi/problemset/task/1671)) - Canonical SSSP template on directed graphs with 64-bit distance tracking.

> [!NOTE]
> **Rollover Notice:** **Network Delay Time** (LeetCode 743) and **Path with Minimum Effort** (LeetCode 1631) were moved to [Week 14, Day 1](./week14_day1__network_delay_time.md) for dedicated practice.

You can write and test your code without local setup using the [Online IDE Guide](../misc_references/online-ide.md) ([Judge0 IDE](https://ide.judge0.com/)).

---

## Session Resources

- **Shortest Routes I:** [CSES 1671](https://cses.fi/problemset/task/1671)
- **Dijkstra Follow-up Problems (Moved to Week 14, Day 1):** [Week 14, Day 1](./week14_day1__network_delay_time.md)
- **Algorithm Animations:** [VisuAlgo Single-Source Shortest Paths](https://visualgo.net/en/sssp)
- **Graph Visualizer:** [CS Academy Graph Editor](https://csacademy.com/app/graph_editor/)
- **Online IDE:** [Online IDE Guide](../misc_references/online-ide.md) ([Judge0 IDE](https://ide.judge0.com/))

---

<details>
<summary>1. Dijkstra's Algorithm Fundamentals and Mechanics</summary>

### The Problem

Given a directed or undirected graph with **non-negative edge weights** and a source vertex $s$, find the shortest path from $s$ to all other vertices.

### The Mental Model: Concentric Ripple Expansion

Think of Dijkstra as Breadth-First Search (BFS) where edges have varying lengths:
- In unweighted BFS, edges take 1 step, so a standard queue expands in uniform concentric layers: distance 1, distance 2, distance 3.
- In weighted graphs with non-negative weights, time along edges varies. A priority queue (min-heap) allows us to always process the next event that happens earliest in time.

![Dijkstra Example Graph](../misc_references/images/dijkstra_example1.png)

Path to $B$:
- Direct edge $s \to B$ costs 5.
- Path via $A$: $s \to A \to B$ costs $2 + 1 = 3$.
Dijkstra relaxes edges through the cheapest intermediate vertex first, discovering the optimal path of cost 3 before considering longer paths.

---

### Core Implementation Pattern

#### Python Template

```py
import heapq


def dijkstra(num_nodes: int, adj_list: list[list[tuple[int, int]]], source: int):
    cost_to_reach = [float("inf") for _ in range(num_nodes + 1)]
    cost_to_reach[source] = 0

    # Priority queue (min-heap) stores pairs of (cost, node)
    pq = [(0, source)]

    while pq:
        cur_node_cost, cur_node = heapq.heappop(pq)

        # Skip stale entries pushed before a shorter route was found
        if cur_node_cost > cost_to_reach[cur_node]:
            continue

        for node, edge_cost in adj_list[cur_node]:
            new_cost = cur_node_cost + edge_cost
            if new_cost < cost_to_reach[node]:
                cost_to_reach[node] = new_cost
                heapq.heappush(pq, (new_cost, node))

    return cost_to_reach
```

#### C++20 Template (Clean Struct with Custom Comparator)

```cpp
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

struct Edge {
    int to;
    long long weight;

    // Custom comparator for min-heap (smaller distance pops first)
    bool operator<(const Edge& other) const {
        return weight > other.weight;
    }
};

vector<long long> dijkstra(int num_nodes, const vector<vector<Edge>>& adj, int source) {
    const long long INF = 1e18;
    vector<long long> dist(num_nodes + 1, INF);
    priority_queue<Edge> pq;

    dist[source] = 0;
    pq.push({source, 0});

    while (!pq.empty()) {
        auto [node, curr_dist] = pq.top();
        pq.pop();

        if (curr_dist > dist[node]) {
            continue;
        }

        for (const auto& edge : adj[node]) {
            if (dist[node] + edge.weight < dist[edge.to]) {
                dist[edge.to] = dist[node] + edge.weight;
                pq.push({edge.to, dist[edge.to]});
            }
        }
    }

    return dist;
}
```

</details>

---

<details>
<summary>2. Correctness Intuition: Why Detours Cannot Beat Dijkstra</summary>

### Why Does Dijkstra Work?

Dijkstra is fundamentally a **greedy algorithm**. It claims that the moment a vertex $u$ is popped from the min-heap with distance $d$, that distance is **finalized and guaranteed optimal**.

Why can't some complicated detour through unvisited vertices reach $u$ with a smaller cost later?

```mermaid
flowchart LR
    subgraph Visited ["Settled Nodes"]
        s((Source s))
    end

    subgraph Unvisited ["Unvisited Nodes in Heap"]
        u["u (dist = 4, popped now)"]
        v["v (dist = 7, waiting in heap)"]
    end

    s == "Known path (cost = 4)" ==> u
    s -. "Path to v (cost = 7)" .-> v
    v -. "Any detour to u (+ extra edges >= 0)" .-> u
```

Look at the choice the algorithm faces:
1. **We consider the minimum first**: The min-heap pops $u$ because its tentative distance ($dist[u] = 4$) is the smallest in the queue.
2. **Every other unexplored option is already more expensive**: Any unvisited node $v$ still in the heap already has $dist[v] \ge dist[u]$ (here $7 \ge 4$), or else it would have been popped before $u$.
3. **Detours can only add cost**: All edge weights are non-negative ($w \ge 0$). Because path costs are monotonically non-decreasing, extending a path through $v$ can only add on top of what we already have:
   $$\text{cost of detour} = dist[v] + \text{extra edges} \ge 7 + 0 = 7 \ge 4$$
   A detour that already starts at 7 can never reach $u$ with a cost under 4.

Therefore, the moment $u$ comes out of the min-heap, no future detour can ever beat $dist[u]$. Its distance is locked in.

---

### Why Negative Edge Weights Break Dijkstra

If a graph contains an edge with negative weight $w(a, b) < 0$, extending a path can **decrease** its total cost.

Consider this counterexample:
```mermaid
flowchart LR
    s((s)) -- "3" --> A((A))
    s -- "5" --> B((B))
    B -- "-4" --> A
```

1. Source is $s$. Min-heap contains $(3, A)$ and $(5, B)$.
2. Dijkstra greedily pops $A$ first with distance 3 and declares $dist[A] = 3$ finalized.
3. Later, Dijkstra pops $B$ with distance 5, and relaxes edge $B \to A$:
   $$dist[B] + (-4) = 5 - 4 = 1$$
4. The true shortest path to $A$ is $s \to B \to A$ with cost 1, but Dijkstra had already finalized $A$ at cost 3!
5. This failure demonstrates why non-negative weights are a non-negotiable prerequisite for Dijkstra's algorithm.

</details>

---

<details>
<summary>3. Problem 1: Shortest Routes I (CSES 1671)</summary>

### Problem Statement

There are $n$ cities and $m$ flight connections. Your task is to determine the length of the shortest route from city 1 to every city $1, 2, \dots, n$.

- Input: First line has integers $n$ and $m$ ($1 \le n \le 10^5$, $1 \le m \le 2 \cdot 10^5$). Then $m$ lines describe flights: cities $a, b$ and flight length $c$ ($1 \le c \le 10^9$).
- Output: Print $n$ integers: the shortest route from city 1 to cities $1, 2, \dots, n$.

[CSES 1671: Shortest Routes I](https://cses.fi/problemset/task/1671)

### Starter Code (CSES 1671)

```py
import heapq
import sys


def main():
    input = sys.stdin.readline  # to avoid TLE on CSES
    n, m = map(int, input().split())

    adj_list = [list() for _ in range(n + 1)]
    for _ in range(m):
        a, b, c = map(int, input().split())
        adj_list[a].append((b, c))

    # Step 2: Initialize cost_to_reach with infinity, cost_to_reach[1] = 0
    # Step 3: Run Dijkstra with min-heap
    # Step 4: Print all shortest distances separated by spaces
    pass


if __name__ == "__main__":
    main()
```

### Hints

<details>
<summary>Hints</summary>

1. All edge weights are positive, which means standard Dijkstra's algorithm applies directly.
2. In C++, flight lengths can accumulate up to $2 \cdot 10^{14}$. Always use 64-bit integers (`long long`) to prevent overflow.
3. Multiple edges may exist between the same pair of cities. Dijkstra handles parallel edges automatically by relaxing the cheaper edge first.
4. Don't forget the stale entry check: `if cur_node_cost > cost_to_reach[cur_node]: continue`. Without it, you do redundant relaxation work.

</details>

### Solution Idea

<details>
<summary>Solution Idea</summary>

1. Build an adjacency list `adj_list` where `adj_list[cur_node]` stores pairs `(node, edge_cost)`.
2. Initialize `cost_to_reach = [float("inf") for _ in range(n + 1)]` and set `cost_to_reach[1] = 0`.
3. Push `(0, 1)` into a min-heap `pq`.
4. While `pq` is not empty:
   - Pop `(cur_node_cost, cur_node)`. If `cur_node_cost > cost_to_reach[cur_node]`, continue.
   - For each `(node, edge_cost)` in `adj_list[cur_node]`:
     - `new_cost = cur_node_cost + edge_cost`
     - If `new_cost < cost_to_reach[node]`:
       - `cost_to_reach[node] = new_cost`
       - Push `(new_cost, node)` into `pq`.
5. Print `cost_to_reach[1], cost_to_reach[2], ..., cost_to_reach[n]`.

</details>

### Visual Examples and Test Cases

<details>
<summary>Examples, Diagrams, and Test Inputs</summary>

```mermaid
flowchart LR
    1((1)) -- "6" --> 2((2))
    1 -- "2" --> 3((3))
    3 -- "1" --> 2
```

- **Input:**
  ```text
  3 3
  1 2 6
  1 3 2
  3 2 1
  ```
- **Expected Output:**
  ```text
  0 3 2
  ```
- **Explanation:**
  - City 1 to City 1: Distance is 0.
  - City 1 to City 3: Direct edge costs 2.
  - City 1 to City 2: Direct edge costs 6, but path $1 \to 3 \to 2$ costs $2 + 1 = 3$.

</details>

### Code Links

- [Problem Explanation and Complexity Analysis](../problem_solutions/shortest-routes-i/README.md)
- [Python Solution](../problem_solutions/shortest-routes-i/solution.py)
- [C++ Solution](../problem_solutions/shortest-routes-i/solution.cpp)

</details>
