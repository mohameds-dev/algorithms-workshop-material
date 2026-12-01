# COSC 3320 (Dr. Leiss): Exam 2 Review Guide

This guide covers every recurring problem archetype from Dr. Leiss's past Exam 2 papers (`2008`, `2010`, `2012`, `2017`, `2018`). Each section lists the topics involved, the past Exam 2 years where it appeared, and a step-by-step method with worked examples and common traps.

## Quick Exam 2 Topic Map

| # | Problem Archetype | Topics Involved | Past Exam 2 Years |
| :-: | :--- | :--- | :--- |
| 1 | [Virtual Memory: Matrix Page Transfers](#1-virtual-memory-matrix-page-transfers) | Virtual memory, row/column-major layout, LRU, page faults, dirty writebacks | `2008`, `2012`, `2017`, `2018` |
| 2 | [Parameter Passing & Array Aliasing](#2-parameter-passing-and-array-aliasing-checksums--checkprods) | Call by value vs. call by reference, aliasing, time & space complexity | `2008`, `2010`, `2012`, `2017`, `2018` |
| 3 | [Binary Search Trees (BST) & AVL Trees](#3-binary-search-trees-bst-and-avl-tree-operations) | BST insert/delete, balance factors, LL/RR/LR/RL rotations | `2008`, `2010`, `2012`, `2017`, `2018` |
| 4 | [AVL Tree Longest & Shortest Paths](#4-avl-tree-longest-and-shortest-root-to-leaf-paths) | AVL height bounds, Fibonacci AVL trees, recurrence $N(h)$ | `2008`, `2010`, `2012`, `2017`, `2018` |
| 5 | [Heap Construction & HeapSort Tracing](#5-heap-construction-and-heapsort-tracing) | Max-heap array representation, sift-up / sift-down, in-place sorting | `2008`, `2010`, `2012`, `2017`, `2018` |
| 6 | [Optimal Huffman Coding](#6-optimal-huffman-coding-and-expected-length) | Greedy min-heap merging, prefix-free binary codes, expected bit length | `2008`, `2012`, `2017`, `2018` |
| 7 | [Extended Euclid: Multiplicative Inverse](#7-extended-euclidean-algorithm-modular-multiplicative-inverse) | Modular arithmetic, Bezout's identity, Extended Euclidean table | `2008`, `2012` |
| 8 | [DP: Worst-Case Matrix Chain Multiplication](#8-dynamic-programming-worst-case-matrix-chain-multiplication) | Interval DP, maximizing scalar multiplications, parenthesization | `2010` |

---

## 1. Virtual Memory: Matrix Page Transfers

- **Topics Involved:** Virtual Memory Management (VMM), 2D array memory mapping (row-major vs. column-major), stride and spatial locality, LRU page replacement, dirty page writebacks.
- **Past Exam 2 Appearances:** `2008` (Q1), `2012` (Q1), `2017` (Q1), `2018` (Q1). *(Also appears regularly on Exam 1 and the Final.)*

### Step-by-Step Guide

1. **Extract the 5 parameters from the problem statement:**
   - Matrix dimension $N$ (arrays are $1:N, 1:N$; each element = $1$ word).
   - Page size $P$ (words per page). Pages per row (or column) $= N / P$. Total pages per matrix $= N^2 / P$.
   - Active memory set size $M$ (maximum number of page frames that fit in RAM at once).
   - Mapping order: **row-major** (elements in the same row are contiguous) or **column-major** (elements in the same column are contiguous).
   - Replacement policy: **LRU** (Least Recently Used).

2. **List every array read and write in the inner loop body:**
   - Example: `A[I, J] := A[I, J] * B[512 - I + 1, J]` performs **1 read of `A`**, **1 read of `B`**, and **1 write to `A`** per iteration.
   - Note: writing to `A[I, J]` happens right after reading `A[I, J]`, so the page is already in RAM for the write. However, writing marks that page **dirty**, which means **when the page is later evicted from RAM, it costs 1 extra page transfer (writeback to disk)**.

3. **Check whether each array access is sequential (contiguous) or strided:**
   - Look at the **innermost loop variable** (usually `J`).
   - **Sequential access (stride = 1):** The innermost loop variable moves along the contiguous dimension.
     - Row-major + `J` is the *second* index (`A[I, J]` or `B[I, J]`) -> sequential across a row.
     - Column-major + `J` is the *first* index (`B[J, I]`) -> sequential down a column.
     - A single pass of length $N$ touches $N / P$ pages in order, using each loaded page $P$ times before moving to the next.
   - **Strided access (stride = $N$):** The innermost loop variable moves across the non-contiguous dimension.
     - Column-major + `J` is the *second* index (`A[I, J]`).
     - Row-major + `J` is the *first* index (`A[J, I]`).
     - Every increment of `J` jumps by $N$ words. As long as $N \ge P$, every step of the inner loop lands on a **different page** ($N$ distinct pages per inner-loop pass).

4. **Compare the working set of one inner-loop pass against $M$:**
   - Count how many distinct pages are touched before a page is needed again.
   - **Case A (misses every access):** If an array is traversed with stride $N \ge P$ and the number of pages touched before revisiting any page exceeds $M$ (for example, $N > M$, or total pages across `A` and `B` per pass exceed $M$), LRU evicts every page before it can be reused.
     - Each read costs **1 transfer** (disk to RAM).
     - Each modified page that gets evicted costs **1 dirty writeback** (RAM to disk).
     - If an array is both read and written on every step and misses every time, it costs **2 transfers per element** (1 read + 1 writeback).
   - **Case B (sequential pass fits or uses 1 page at a time):** If an array is traversed sequentially along a row/column of $N/P$ pages, loading it once for the inner loop costs only $N/P$ transfers per outer iteration (provided it is not evicted mid-page by the other array, which holds whenever $M \ge 2$).

5. **Sum all transfers:**
   $$\text{Total Transfers} = \text{Reads}(A) + \text{Writebacks}(A) + \text{Reads}(B) + \text{Writebacks}(B)$$

### Worked Exam 2 Example (`2012`, `2018`)

> Given $P = 128$ words, $M = 256$ pages, LRU, arrays $A, B$ of size $(1:512, 1:512)$ in **column-major** order:
> ```text
> for I := 1 to 512 do
>   for J := 1 to 512 do
>     A[I, J] := A[I, J] * B[512 - I + 1, J]
> ```

1. **Mapping vs. inner loop:** Both `A[I, J]` and `B[512 - I + 1, J]` fix the row and vary column `J` in the inner loop. Under **column-major** order, varying the column index jumps by $512$ words ($4$ pages) per step.
2. **Working set vs. $M$:** One `J` loop touches $512$ distinct pages of `A` and $512$ distinct pages of `B` ($1024$ pages total), while $M = 256 < 512$. Under LRU, every page is evicted before it is revisited on the next `I` iteration.
3. **Per iteration of `(I, J)`:**
   - Read `A[I, J]`: 1 page read.
   - Read `B[512 - I + 1, J]`: 1 page read.
   - Write `A[I, J]`: marks `A`'s page dirty -> 1 page writeback upon eviction.
4. **Total:**
   $$3 \times 512 \times 512 = 786,432 \text{ page transfers}$$

*(Watch out for the Final/Exam 1 variation `A[I, J] := A[I, J] * B[J, I]` in column-major order: there `B[J, I]` is sequential down column `I`, so `B` only uses $N/P$ page reads per outer iteration instead of $N$.)*

---

## 2. Parameter Passing and Array Aliasing (`CheckSums` / `CheckProds`)

- **Topics Involved:** Call by value, call by reference, pointer/slice aliasing, function time and auxiliary space complexity.
- **Past Exam 2 Appearances:** `2008` (Q2), `2010` (Q2), `2012` (Q2), `2017` (Q2), `2018` (Q2). *(Appears on every Exam 2.)*

### Step-by-Step Guide

1. **Read the required computation carefully:**
   - `CheckSums(A, B, C)` (`2008`, `2010`): `B[i]` gets the sum of row `i` of `A`; `C[i]` gets the sum of column `i` of `A`.
   - `CheckProds(A, B, C)` (`2012`, `2017`, `2018`): `B[i]` gets the product of row `i` of `A`; `C[i]` gets the product of column `i` of `A`.
   - `A` is $(1:n, 1:n)$; `B` and `C` are vectors of size $(1:n)$.

2. **Spot the aliasing trap in the Warning:**
   - The exam warning always tests a call like:
     `CheckProds(D[1:n, 1:n], D[1:n, 1], D[1, 1:n])`
   - Here `A`, `B`, and `C` all point into the **same** matrix `D` (`B` aliases column 1 of `D`, and `C` aliases row 1 of `D`).
   - If you pass `A`, `B`, `C` all by reference and write directly into `B[i]` and `C[i]` inside the computation loop, you **overwrite `D[i, 1]` and `D[1, i]` before later iterations read them**, producing wrong answers.

3. **Choose one of the two valid parameter-passing designs (and match your complexity to it):**
   - **Option 1 (Optimal space, $O(n)$ extra space): Pass `A`, `B`, `C` all by reference, and use local temporary vectors `B_tmp[1:n]` and `C_tmp[1:n]`.**
     1. Compute all row sums/products into `B_tmp[1:n]` and column sums/products into `C_tmp[1:n]` without modifying `B` or `C` yet.
     2. Only after reading all of `A` is finished, copy `B_tmp` into `B` and `C_tmp` into `C`.
     - **Time:** $\Theta(n^2)$ (double loop over $n \times n$, plus $O(n)$ copy).
     - **Extra space (beyond actual parameters):** $\Theta(n)$ for the two local $1:n$ arrays.
   - **Option 2 (Simpler body, $O(n^2)$ extra space): Pass `A` by value, and pass `B` and `C` by reference.**
     1. Passing `A` by value makes a private $n \times n$ copy of `A` upon entering the function, so modifying `B` and `C` in-place never corrupts the copy of `A`.
     2. You cannot pass `B` or `C` by value because the caller must receive the updated vectors.
     - **Time:** $\Theta(n^2)$ (copying `A` takes $n^2$, computation takes $n^2$).
     - **Extra space (beyond actual parameters):** $\Theta(n^2)$ for the value-parameter copy of `A`.

4. **Double check edge cases in the code:**
   - Initialize accumulators properly: `0` for `CheckSums`, `1` for `CheckProds`.
   - Use 1-based indexing `(1..n)` to match the exam specification.
   - Explicitly write out **both** the parameter passing mode for each parameter (`A`, `B`, `C`) and the justification for time and extra space complexity.

### Worked Example (`CheckProds`, Option 1)

```text
function CheckProds(var A[1:n, 1:n], var B[1:n], var C[1:n])  // all passed by reference
    allocate B_tmp[1:n], C_tmp[1:n]
    for i := 1 to n do
        B_tmp[i] := 1
        C_tmp[i] := 1
        for j := 1 to n do
            B_tmp[i] := B_tmp[i] * A[i, j]
            C_tmp[i] := C_tmp[i] * A[j, i]
    for i := 1 to n do
        B[i] := B_tmp[i]
        C[i] := C_tmp[i]
```

- **Time complexity:** $\Theta(n^2)$ from the nested loops ($+ O(n)$ for the final copy).
- **Space complexity (excluding actual parameters):** $\Theta(n)$ for `B_tmp` and `C_tmp`. (In Option 2, where `A` is passed by value and `B, C` by reference, `B_tmp`/`C_tmp` are unnecessary, but space complexity becomes $\Theta(n^2)$ for copying `A`.)

---

## 3. Binary Search Trees (BST) and AVL Tree Operations

- **Topics Involved:** Unbalanced BST insertion and deletion (in-order predecessor/successor replacement), AVL balance factor, single rotations (LL, RR), double rotations (LR, RL).
- **Past Exam 2 Appearances:** `2008` (Q3), `2010` (Q3), `2012` (Q3), `2017` (Q3), `2018` (Q3). *(Appears on every Exam 2; also on Finals as Q6.)*

### Step-by-Step Guide

#### Part A: Unbalanced BST
1. **Insertions:** Start from an empty tree. For each key in order, go left if smaller, right if larger, and attach as a new leaf. Draw the tree after **every** insertion.
2. **Deletions:** For each key to delete:
   - **0 children (leaf):** Remove it.
   - **1 child:** Splice the node out by connecting its parent directly to its single child.
   - **2 children:** Replace the node's key with either its **in-order predecessor** (largest key in its left subtree) or **in-order successor** (smallest key in its right subtree), then delete that predecessor/successor (which has at most 1 child). Stay consistent throughout the exam.

#### Part B: Balanced Binary Search Tree (AVL Tree)
1. **Track heights and balance factors:**
   $$\text{BF}(v) = \text{height}(\text{left}(v)) - \text{height}(\text{right}(v)) \in \{-1, 0, +1\}$$
   (Empty child has height $-1$; leaf has height $0$.)
2. **Insert one key at a time:**
   - Insert using standard BST rules.
   - Walk back up to the root updating heights. At the **first (lowest)** ancestor $Z$ with $|\text{BF}(Z)| = 2$, apply the matching rotation:
     - $\text{BF}(Z) = +2$ and $\text{BF}(Z.\text{left}) \ge 0$: **LL (Single Right rotation at $Z$)**
     - $\text{BF}(Z) = +2$ and $\text{BF}(Z.\text{left}) = -1$: **LR (Double Left-Right: rotate $Z.\text{left}$ left, then $Z$ right)**
     - $\text{BF}(Z) = -2$ and $\text{BF}(Z.\text{right}) \le 0$: **RR (Single Left rotation at $Z$)**
     - $\text{BF}(Z) = -2$ and $\text{BF}(Z.\text{right}) = +1$: **RL (Double Right-Left: rotate $Z.\text{right}$ right, then $Z$ left)**
   - One single or double rotation always restores the entire AVL tree after an insertion.
   - Label the rotation type clearly next to each step! *(Note on naming: some students label by the direction of imbalance `LR`/`RL` and others by the rotation direction; writing the full name like "RL imbalance: right at X, left at Z" removes any ambiguity.)*
3. **Delete one key at a time:**
   - Delete using standard BST deletion.
   - Walk **all the way up to the root**, checking balance factors at every ancestor. Unlike insertion, **deletion can trigger multiple rotations** on the path to the root.
   - Watch the $\text{BF} = 0$ child case on deletion: if $\text{BF}(Z) = +2$ and $\text{BF}(Z.\text{left}) = 0$, a **single right rotation** fixes it; if $\text{BF}(Z) = -2$ and $\text{BF}(Z.\text{right}) = 0$, a **single left rotation** fixes it.

### Quick Rotation Sanity Check
- After any rotation on subtree `(a, b, c)` where `a < b < c`, the new root of that 3-node group must preserve in-order order `a < b < c` (`b` becomes parent of `a` and `c`), and any orphaned middle child moves to stay between its two neighboring keys.

---

## 4. AVL Tree Longest and Shortest Root-to-Leaf Paths

- **Topics Involved:** AVL height bounds, Fibonacci AVL trees (minimal-node trees of maximal height), logarithmic bounds.
- **Past Exam 2 Appearances:** `2008` (Q6), `2010` (Q5), `2012` (Q6), `2017` (Q6), `2018` (Q6). *(Appears on every Exam 2.)*

### Step-by-Step Guide

Exam 2 always asks: *"For a balanced search tree (AVL tree) containing $n$ elements, determine (in terms of $n$): (a) the length of a longest path from the root to a leaf, (b) the length of a shortest path from the root to a leaf. Hint: Consider an AVL tree with $n$ nodes that is of maximal height."*

1. **Understand what the Hint is pointing to (Maximal-Height / Fibonacci AVL Tree):**
   - Let $N(h)$ be the **minimum** number of nodes in an AVL tree of height $h$ (counting edges from root to deepest leaf, so $N(0) = 1$, $N(1) = 2$):
     $$N(h) = N(h - 1) + N(h - 2) + 1$$
   - Unrolling gives $N(h) = F_{h+3} - 1$, where $F_k$ is the $k$-th Fibonacci number ($F_1 = 1, F_2 = 1, F_3 = 2, F_4 = 3, \dots$).
   - Since $F_k \approx \frac{\phi^k}{\sqrt{5}}$ with $\phi = \frac{1 + \sqrt{5}}{2} \approx 1.618$, solving $n \ge N(h)$ for $h$ gives the **maximum possible height** of an $n$-node AVL tree:
     $$h_{\max} \le \log_\phi(n) \approx 1.44 \log_2(n) = \Theta(\log n)$$

2. **Answer (a) Longest path from root to a leaf:**
   - In an AVL tree of $n$ nodes, the longest root-to-leaf path is the height $h$ of the tree.
   - Lower bound (best/most compact AVL tree): $\lfloor \log_2 n \rfloor$.
   - Upper bound (maximal-height Fibonacci AVL tree): $\approx 1.44 \log_2 n$ (more precisely $\lfloor \log_\phi(\sqrt{5}(n + 1)) \rfloor - 2$).
   - Asymptotically, the longest path length is $\Theta(\log n)$.

3. **Answer (b) Shortest path from root to a leaf:**
   - In **any** AVL tree of height $h$, every node's left and right subtree heights differ by at most $1$. Following the **shorter** child at each node drops the remaining height by at most $2$ per step (or $1$ if one side is empty when remaining height is $1$).
   - Therefore, in a maximal-height Fibonacci AVL tree of height $h$, the shortest root-to-leaf path has length $\lceil h / 2 \rceil$ (around $0.72 \log_2 n$, still $\Theta(\log n)$).
   - *(Note: in a nearly complete / balanced tree of $n$ nodes, the longest path is $\lfloor \log_2 n \rfloor$ and the shortest path is $\lfloor \log_2 n \rfloor - 1$. Include the $\Theta(\log n)$ bound and explain the Fibonacci AVL tree construction from the Hint so your justification covers both.)*

---

## 5. Heap Construction and HeapSort Tracing

- **Topics Involved:** Binary max-heap array representation, bottom-up or incremental heap insertion, extract-max sorting, $O(n \log n)$ time / $O(1)$ extra space.
- **Past Exam 2 Appearances:** `2008` (Q5), `2010` (Q4), `2012` (Q5), `2017` (Q5), `2018` (Q5). *(Appears on every Exam 2.)*

### Step-by-Step Guide

Notice the exact wording of Part (a) on Exam 2: *"Construct a heap for the following array of numbers ... **Show the array after the insertion of each element into the heap.**"* That means incremental top-down insertion (sift-up as the heap grows from size $1$ to $n$).

1. **Use 1-based array indexing (easiest on paper):**
   - Node at index $i$ has parent $\lfloor i / 2 \rfloor$, left child $2i$, right child $2i + 1$.
   - Max-heap invariant: $A[\lfloor i / 2 \rfloor] \ge A[i]$.

2. **Part (a): Build the Max-Heap element by element:**
   - Start with heap size $k = 1$ containing `A[1]`.
   - For each next element at index $k = 2 \dots n$:
     1. Append `A[k]` to the end of the heap.
     2. **Sift up:** While `k > 1` and `A[k] > A[k / 2]`, swap `A[k]` with its parent `A[k / 2]` and set `k = k / 2`.
     3. Draw/box the array state after each insertion!

3. **Part (b): Sort the array by repeated Extract-Max:**
   - Repeat for heap size $m = n$ down to $2$:
     1. Swap the root `A[1]` (the current maximum) with the last heap element `A[m]`.
     2. Shrink the heap boundary to $m - 1$ (elements $m \dots n$ are now in their final sorted positions).
     3. **Sift down** the new root `A[1]`: while it has a child larger than itself (within `1..m-1`), swap it with its **larger** child.
     4. Show the resulting array (marking the heap vs. sorted suffix) after each extraction!

### Worked Mini-Trace (First 5 elements of `2018`: `8, 1, 2, 6, 5`)

- **Part (a) Insertions:**
  - Insert `8`: `[8]`
  - Insert `1`: `[8, 1]` (`1 < 8`, ok)
  - Insert `2`: `[8, 1, 2]` (`2 < 8`, ok)
  - Insert `6`: `[8, 1, 2, 6]` -> parent of index 4 is index 2 (`1 < 6`), swap -> `[8, 6, 2, 1]`
  - Insert `5`: `[8, 6, 2, 1, 5]` (`5 < 6`, ok)
- **Part (b) First Extraction from `[8, 6, 2, 1, 5]`:**
  - Swap `8` and `5` -> `[5, 6, 2, 1 | 8]`
  - Sift down `5` (children `6` and `2`, larger is `6`) -> `[6, 5, 2, 1 | 8]` (sorted suffix: `8`).

---

## 6. Optimal Huffman Coding and Expected Length

- **Topics Involved:** Prefix-free variable-length codes, greedy min-heap tree construction, expected codeword length.
- **Past Exam 2 Appearances:** `2008` (Q4), `2012` (Q4), `2017` (Q4), `2018` (Q4). *(Also appears on Finals as Q7.)*

### Step-by-Step Guide

1. **Normalize frequencies:**
   - Probabilities are usually given with a common denominator $D$ (e.g., `/28` in `2008`/`2012`, `/40` in `2017`/`2018`, `/64` on Finals).
   - Verify the numerators sum to $D$, then work with integer weights $w_i$ to avoid fraction arithmetic errors.

2. **Sort symbols in non-decreasing order of weight:**
   - Write each symbol as a leaf node with its weight $w_i$.

3. **Repeatedly merge the two smallest weights:**
   - Pick the two available tree roots with the smallest weights $w_a \le w_b$.
   - Combine them under a new internal node with weight $w_a + w_b$.
   - Put the new internal node back into the pool of available roots.
   - Repeat until 1 root remains (total weight $D$).

4. **Assign bits and read off codewords:**
   - Label every left branch `0` and every right branch `1` (the choice is arbitrary as long as it is consistent, because only prefix-freeness and bit lengths matter for expected length).
   - Trace from the root to each symbol's leaf to write its binary codeword and length $l_i$.

5. **Compute the expected length $L$:**
   $$L = \sum_{i} p_i \cdot l_i = \frac{1}{D} \sum_{i} w_i \cdot l_i$$
   - Keep the exact fraction/decimal (e.g., `110/40 = 2.75`, `74/28 = 2.6429`).

### Worked Exam 2 Example (`2017`, `2018`)

> Symbols with probabilities out of $40$: `a: 1, b: 2, c: 3, d: 4, e: 5, f: 6, g: 8, h: 11`.

1. **Merges (working with numerators):**
   - `a(1) + b(2) -> 3`
   - `3 + c(3) -> 6`
   - `d(4) + e(5) -> 9`
   - `6 + f(6) -> 12`
   - `g(8) + 9 -> 17`
   - `h(11) + 12 -> 23`
   - `17 + 23 -> 40`
2. **Resulting codeword lengths:**
   - Length 5: `a` (`1`), `b` (`2`) -> $5(1 + 2) = 15$
   - Length 4: `c` (`3`) -> $4(3) = 12$
   - Length 3: `d` (`4`), `e` (`5`), `f` (`6`) -> $3(4 + 5 + 6) = 45$
   - Length 2: `g` (`8`), `h` (`11`) -> $2(8 + 11) = 38$
3. **Expected length:**
   $$L = \frac{15 + 12 + 45 + 38}{40} = \frac{110}{40} = 2.75 \text{ bits/symbol}$$

---

## 7. Extended Euclidean Algorithm: Modular Multiplicative Inverse

- **Topics Involved:** GCD, Bezout's identity ($m \cdot x + a \cdot y = 1$), Extended Euclidean Algorithm, modular normalization.
- **Past Exam 2 Appearances:** `2008` (Q7), `2012` (Q7). *(Also appears on Finals as Q5.)*

### Step-by-Step Guide

Problem form: *"Compute the multiplicative inverse of $a$ with respect to $m$"* (find $y \in \{1, \dots, m - 1\}$ such that $a \cdot y \equiv 1 \pmod m$).

1. **Set up the 4-column table** maintaining the invariant $a_i = x_i \cdot m + y_i \cdot a$ at every row $i$:

   | Row $i$ | $a_i$ | $x_i$ | $y_i$ | $q_i$ |
   | :-: | :-: | :-: | :-: | :-: |
   | 0 | $m$ | $1$ | $0$ | |
   | 1 | $a$ | $0$ | $1$ | |

   *(Note: if $a > m$, as in `65,536` w.r.t. `32,677` in `2012`, the same setup still works; row 2 simply gets $q_2 = 0$, $a_2 = m$, swapping the values cleanly on row 3.)*

2. **Iterate until $a_i = 1$:**
   For each new row $i \ge 2$:
   - Quotient: $q_i = \lfloor a_{i-2} / a_{i-1} \rfloor$
   - Remainder: $a_i = a_{i-2} - q_i \cdot a_{i-1}$
   - Update $x_i = x_{i-2} - q_i \cdot x_{i-1}$
   - Update $y_i = y_{i-2} - q_i \cdot y_{i-1}$

3. **Read off the raw inverse:**
   - When $a_k = 1$, you have $1 = x_k \cdot m + y_k \cdot a$.
   - Take $y_k$ (the coefficient of $a$!). Be careful not to accidentally grab $x_k$ (the coefficient of $m$).

4. **Normalize into $[1, m - 1]$:**
   - If $y_k < 0$, add multiples of $m$ (or compute $y_k \bmod m + m$).
   - If $y_k \ge m$, take $y_k \bmod m$.

5. **Quick verification:** Check that $(a \cdot y) \bmod m = 1$ (check the last digit first as a fast sanity check on arithmetic).

### Worked Exam 2 Example (`2012`)

> Compute the multiplicative inverse of `65,536` with respect to `32,677`.

Putting `65,536` in row 0 and `32,677` in row 1 (or vice versa, just track which column belongs to `65,536`):

| $i$ | $a_i$ | $x_i$ (coeff of `65536`) | $y_i$ (coeff of `32677`) | $q_i$ |
| :-: | :-: | :-: | :-: | :-: |
| 0 | 65536 | 1 | 0 | |
| 1 | 32677 | 0 | 1 | |
| 2 | 182 | 1 | -2 | 2 |
| 3 | 99 | -179 | 359 | 179 |
| 4 | 83 | 180 | -361 | 1 |
| 5 | 16 | -359 | 720 | 1 |
| 6 | 3 | 1975 | -3961 | 5 |
| 7 | 1 | -10234 | 20525 | 5 |

- From row 7: $(-10234)(65536) + (20525)(32677) = 1$.
- The coefficient of `65536` is $-10234$.
- Normalize modulo `32677`: $-10234 + 32677 = \mathbf{22,443}$.

---

## 8. Dynamic Programming: Worst-Case Matrix Chain Multiplication

- **Topics Involved:** Dynamic programming on intervals, matrix chain scalar multiplication cost, reconstructing optimal/worst parenthesization.
- **Past Exam 2 Appearances:** `2010` (Q1). *(Usually appears as Q4 on Exam 1: `2008`, `2012`, `2014`, `2018`.)*

### Step-by-Step Guide

1. **Extract the dimension sequence $p_0, p_1, \dots, p_n$:**
   - For a chain $M_1 \times M_2 \times \dots \times M_n$ where $M_i$ has dimensions $p_{i-1} \times p_i$:
   - Example (`2010`): $M_{4,3} \cdot M_{3,2} \cdot M_{2,4} \cdot M_{4,4}$ gives $n = 4$ matrices and $p = [4, 3, 2, 4, 4]$.

2. **Define the DP table $S[i, j]$:**
   - $S[i, j]$ = **maximum** (worst-case) scalar multiplications to compute $M_i \cdots M_j$.
   - Base cases: $S[i, i] = 0$ for all $i = 1 \dots n$.
   - Recurrence for $i < j$:
     $$S[i, j] = \max_{i \le k < j} \left( S[i, k] + S[k + 1, j] + p_{i-1} \cdot p_k \cdot p_j \right)$$
   - Record the split index $k$ that achieved the maximum so you can reconstruct the parenthesization.

3. **Fill the table by increasing chain length $L = 2, 3, \dots, n$ (diagonals):**
   - Length 2: $S[i, i+1] = p_{i-1} \cdot p_i \cdot p_{i+1}$.
   - Length 3: try $k = i$ and $k = i + 1$, take the `max`.
   - Continue until $S[1, n]$.

4. **Reconstruct the parenthesization:**
   - Start at `split[1, n] = k`: wrap `(M_1 ... M_k) * (M_{k+1} ... M_n)`, then recursively expand each half using its recorded `split`.
   - Verify by multiplying the parenthesized expression out directly and summing the scalar multiplications.

### Worked Exam 2 Example (`2010`)

> Chain: $M_{4,3} \cdot M_{3,2} \cdot M_{2,4} \cdot M_{4,4}$, so $p = [4, 3, 2, 4, 4]$.

1. **Length 2:**
   - $S[1, 2] = 4 \cdot 3 \cdot 2 = 24$
   - $S[2, 3] = 3 \cdot 2 \cdot 4 = 24$
   - $S[3, 4] = 2 \cdot 4 \cdot 4 = 32$
2. **Length 3:**
   - $S[1, 3]$:
     - $k = 1$: $0 + 24 + 4 \cdot 3 \cdot 4 = 72$
     - $k = 2$: $24 + 0 + 4 \cdot 2 \cdot 4 = 56$
     - Max: $S[1, 3] = 72$ at $k = 1$.
   - $S[2, 4]$:
     - $k = 2$: $0 + 32 + 3 \cdot 2 \cdot 4 = 56$
     - $k = 3$: $24 + 0 + 3 \cdot 4 \cdot 4 = 72$
     - Max: $S[2, 4] = 72$ at $k = 3$.
3. **Length 4:**
   - $S[1, 4]$:
     - $k = 1$: $0 + 72 + 4 \cdot 3 \cdot 4 = 120$
     - $k = 2$: $24 + 32 + 4 \cdot 2 \cdot 4 = 88$
     - $k = 3$: $72 + 0 + 4 \cdot 4 \cdot 4 = 136$
     - Max: $S[1, 4] = \mathbf{136}$ at $k = 3$.
4. **Worst-case parenthesization:**
   - Split $(1, 4)$ at $k = 3$: $(M_1 M_2 M_3) \cdot M_4$.
   - Split $(1, 3)$ at $k = 1$: $((M_{4,3} \cdot (M_{3,2} \cdot M_{2,4})) \cdot M_{4,4})$.
   - Check: $24 + 48 + 64 = 136$.
