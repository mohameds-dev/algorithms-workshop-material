# Week 14, Day 1 (November 24, 2026)

## Today

Today we continue with Dijkstra's algorithm by applying it to concurrent network broadcast (rolled over from Week 13, Day 2), along with a follow-up grid variant:
1. **Dijkstra Recap:** Min-heap relaxation and the non-negative edge weight requirement ([Week 13, Day 2](./week13_day2__dijkstra.md)).
2. **Problem 1: Network Delay Time** ([LeetCode 743](https://leetcode.com/problems/network-delay-time/)) - Simultaneous broadcast propagation and reachability verification.
3. **Follow-up / Stretch Practice: Path with Minimum Effort** ([LeetCode 1631](https://leetcode.com/problems/path-with-minimum-effort/)) - Applied Minimax Dijkstra on 2D implicit grid graphs.

> [!NOTE]
> **Schedule Note:** There was no Day 2 session this week (November 26, 2026) due to Thanksgiving break.

You can write and test your code without local setup using the [Online IDE Guide](../misc_references/online-ide.md) ([Judge0 IDE](https://ide.judge0.com/)).

---

## Session Resources

- **Dijkstra Fundamentals & Shortest Routes I:** [Week 13, Day 2](./week13_day2__dijkstra.md)
- **Network Delay Time:** [LeetCode 743](https://leetcode.com/problems/network-delay-time/)
- **Path with Minimum Effort:** [LeetCode 1631](https://leetcode.com/problems/path-with-minimum-effort/)
- **Algorithm Animations:** [VisuAlgo Single-Source Shortest Paths](https://visualgo.net/en/sssp)
- **Graph Visualizer:** [CS Academy Graph Editor](https://csacademy.com/app/graph_editor/)
- **Online IDE:** [Online IDE Guide](../misc_references/online-ide.md) ([Judge0 IDE](https://ide.judge0.com/))

---

<details>
<summary>1. Problem 1: Network Delay Time (LeetCode 743)</summary>

### Problem Statement

You are given a network of $n$ nodes labeled from $1$ to $n$. You are also given `times`, a list of directed edges `times[i] = [ui, vi, wi]`, where $w_i$ is the travel time from $u_i$ to $v_i$.

We send a signal from a given node $k$. Return the minimum time it takes for all $n$ nodes to receive the signal. If it is impossible for all $n$ nodes to receive the signal, return `-1`.

[LeetCode 743: Network Delay Time](https://leetcode.com/problems/network-delay-time/)

### Starter Code (LeetCode 743)

```py
import heapq


class Solution:
    def networkDelayTime(
        self, times: list[list[int]], n: int, k: int
    ) -> int:
        num_nodes = n
        source = k
        # Step 1: Build adjacency list for 1-indexed nodes
        # Step 2: Run Dijkstra starting from source node
        # Step 3: Find maximum distance among all nodes 1 to num_nodes
        # Step 4: If any node has distance infinity, return -1; else return max distance
        pass
```

### Hints

<details>
<summary>Hints</summary>

1. Signals spread concurrently along all paths. The moment a node receives the signal is its shortest path distance from the source node.
2. The network is fully notified when the last reachable node receives the signal: $\max_{1 \le i \le n} dist[i]$.
3. If any node has distance $\infty$ after Dijkstra terminates, the graph is not fully reachable from the source; return `-1`.

</details>

### Solution Idea

<details>
<summary>Solution Idea</summary>

1. Construct directed adjacency list `adj_list` of size `n + 1`.
2. Initialize `cost_to_reach = [INF for _ in range(n + 1)]` and `cost_to_reach[k] = 0`.
3. Push `(0, k)` into min-heap `pq`.
4. Run standard Dijkstra to compute shortest paths to all nodes.
5. Take `max_cost = max(cost_to_reach[1:])`.
6. Return `max_cost` if `max_cost < INF` else `-1`.

</details>

### Visual Examples and Test Cases

<details>
<summary>Examples, Diagrams, and Test Inputs</summary>

```mermaid
flowchart LR
    2((2)) -- "1" --> 1((1))
    2 -- "1" --> 3((3))
    3 -- "1" --> 4((4))
```

- **Example 1:**
  - `times = [[2, 1, 1], [2, 3, 1], [3, 4, 1]], n = 4, k = 2`
  - **Expected Output:** `2`
  - **Explanation:** Node 2 reaches node 1 at time 1, node 3 at time 1, and node 4 at time $1 + 1 = 2$. Maximum time is 2.
- **Example 2:**
  - `times = [[1, 2, 1]], n = 2, k = 2`
  - **Expected Output:** `-1`
  - **Explanation:** Signal starts at node 2, but there are no outgoing edges from node 2 to node 1. Node 1 is unreachable.

</details>

### Code Links

- [Problem Explanation and Complexity Analysis](../problem_solutions/network-delay-time/README.md)
- [Python Solution](../problem_solutions/network-delay-time/solution.py)
- [C++ Solution](../problem_solutions/network-delay-time/solution.cpp)

</details>

---

<details>
<summary>2. Follow-up Practice: Path with Minimum Effort (LeetCode 1631)</summary>

### Problem Statement

You are a hiker preparing for an upcoming hike. You are given `heights`, a 2D array of size `rows x columns`, where `heights[row][col]` represents the height of cell `(row, col)`.

A route's **effort** is the maximum absolute difference in heights between two consecutive cells of the route.

Return the minimum effort required to travel from the top-left cell `(0, 0)` to the bottom-right cell `(rows - 1, columns - 1)`.

[LeetCode 1631: Path with Minimum Effort](https://leetcode.com/problems/path-with-minimum-effort/)

### Starter Code (LeetCode 1631)

```py
import heapq


class Solution:
    def minimumEffortPath(self, heights: list[list[int]]) -> int:
        rows = len(heights)
        cols = len(heights[0])
        # Step 1: Initialize dist 2D matrix with infinity, dist[0][0] = 0
        # Step 2: Min-heap stores tuples of (effort, row, col)
        # Step 3: When target cell (rows - 1, cols - 1) is popped, return its effort immediately
        # Step 4: For adjacent cardinal neighbors, next_effort = max(effort, abs(height_diff))
        pass
```

### Hints

<details>
<summary>Hints</summary>

1. Model the grid as a graph where each cell connects to its 4 cardinal orthogonal neighbors.
2. The edge weight between cells is the absolute height difference: $|heights[row][col] - heights[next\_row][next\_col]|$.
3. When relaxing an edge, the new path effort is $\max(current\_effort, edge\_weight)$.
4. Push `(new_effort, next_row, next_col)` into the min-heap if `new_effort < dist[next_row][next_col]`.
5. Because Dijkstra pops elements in increasing order of effort, the first time you pop `(rows - 1, cols - 1)`, that effort is optimal!

</details>

### Beyond Sum of Weights: Minimax Dijkstra

In standard Dijkstra, distances add up: $dist[v] = dist[u] + weight$.
Here, the metric is **minimax bottleneck**:
$$effort[v] = \max(effort[u], |height[u] - height[v]|)$$

Does Dijkstra work here?
**Yes!** Dijkstra works on any path metric that never decreases when you extend a path:
$$\max(effort[u], \Delta) \ge effort[u]$$
Taking another step can never reduce the maximum effort accumulated so far. The greedy choice invariant holds: whenever cell `(row, col)` is popped from the min-heap, its effort is finalized!

### Solution Idea

<details>
<summary>Solution Idea</summary>

1. Initialize `dist = [[inf] * cols for _ in range(rows)]` and `dist[0][0] = 0`.
2. Push `(0, 0, 0)` (representing `(effort, row, col)`) into min-heap `pq`.
3. While `pq` is not empty:
   - Pop `(effort, row, col)`.
   - If `row == rows - 1 and col == cols - 1`, return `effort`.
   - If `effort > dist[row][col]`, continue.
   - For each cardinal direction `(row_offset, col_offset)`:
     - Check bounds `0 <= next_row < rows and 0 <= next_col < cols`.
     - Calculate `next_effort = max(effort, abs(heights[row][col] - heights[next_row][next_col]))`.
     - If `next_effort < dist[next_row][next_col]`:
       - `dist[next_row][next_col] = next_effort`
       - Push `(next_effort, next_row, next_col)` into `pq`.
4. Return 0.

</details>

### Visual Examples and Test Cases

<details>
<summary>Examples, Diagrams, and Test Inputs</summary>

- **Example 1:**
  - `heights = [[1, 2, 2], [3, 8, 2], [5, 3, 5]]`
  - **Expected Output:** `2`
  - **Explanation:** The route `(0, 0) -> (1, 0) -> (2, 0) -> (2, 1) -> (2, 2)` has heights `[1, 3, 5, 3, 5]`, where every step has absolute difference 2, giving a maximum difference of 2.
- **Example 2:**
  - `heights = [[1, 2, 3], [3, 8, 4], [5, 3, 5]]`
  - **Expected Output:** `1`
  - **Explanation:** Route `(0, 0) -> (0, 1) -> (0, 2) -> (1, 2) -> (2, 2)` has heights `[1, 2, 3, 4, 5]`, where each step has absolute difference 1.

</details>

### Code Links

- [Problem Explanation and Complexity Analysis](../problem_solutions/path-with-minimum-effort/README.md)
- [Python Solution](../problem_solutions/path-with-minimum-effort/solution.py)
- [C++ Solution](../problem_solutions/path-with-minimum-effort/solution.cpp)

</details>
