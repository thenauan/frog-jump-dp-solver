> 🇧🇷 **Português:** [Leia este README em Português](README.pt-BR.md)

# Minimum Short & Long Jumps via Dynamic Programming (TP3 - Frog Jump)

Practical Assignment 3 developed for the **Algorithms I** course at the Department of Computer Science, **Federal University of Minas Gerais (DCC/UFMG)**.

---

## 📌 Project Overview

A frog wants to cross a river from the starting bank at position $1$ to the opposite bank at position $M$, using $N$ stones placed in increasing order at positions $S_1, S_2, \dots, S_N$. It can perform two types of forward jumps:

- **Short jump:** maximum distance $X$.
- **Long jump:** maximum distance $Y$ ($X < Y$).

Additionally, the frog can perform at most **$K$ consecutive long jumps** before having to perform a short jump (or reaching the opposite bank). The program computes the **minimum total number of jumps** required to cross the river, or outputs `-1` if crossing is impossible.

---

## 🏗️ Strategy & Implementation Decisions

The solution models the problem with **Dynamic Programming (DP)** optimized via **Monotonic Queues (Sliding Window Minimum)**:

1. **State Formulation (`dp[i][j]`):**
   - The positions array `p` combines the starting bank (`p[0] = 1`), the $N$ stones, and the destination bank (`p[n + 1] = M`).
   - `dp[i][j]` stores the minimum number of jumps to reach position `p[i]` after exactly `j` consecutive long jumps ($0 \le j \le K$).
   - `min_global[i]` tracks $\min_{0 \le j \le K} \text{dp}[i][j]$, the best cost to reach position `i` regardless of the consecutive long-jump count.

2. **Amortized $O(1)$ Transitions with `std::deque`:**
   - **Short jump (`dp[i][0]`):** resets the consecutive long-jump counter and can originate from any earlier position `t` with $p[i] - p[t] \le X$. The monotonic deque `dq_short` maintains candidate indices ordered by `min_global[t]`.
   - **Long jump (`dp[i][j]`, $1 \le j \le K$):** increments the consecutive long-jump counter and can originate from any earlier position `t` with $p[i] - p[t] \le Y$ in state `j - 1`. Each exhaustion level maintains its own monotonic deque `dq_long[j - 1]`.

3. **Eliminating Quadratic Time:**
   - A naive DP would take $O(N^2 \cdot K)$, which exceeds the time limit for $N \le 10^5$. With monotonic deques, each index is pushed and popped at most once per deque, reducing total runtime to $O(N \cdot K)$.

---

## ⏱️ Complexity Analysis

* **Time:** $O(N \cdot K)$, since each of the $N + 2$ positions updates $K + 1$ states with amortized $O(1)$ monotonic deque operations.
* **Space:** $O(N \cdot K)$, for the `dp` table and auxiliary deques (for $N \le 10^5$ and $K \le 100$, memory usage is ~40 MB, well under the 256 MB limit).

---

## 🚀 Build & Run

```bash
# Compile with g++ (C++17)
g++ -O2 -std=c++17 tp3.cpp -o tp3

# Or via Makefile
make

# Run with standard input redirection
./tp3 < input.txt
```

### Examples

**Input 1:**
```text
3 15 1
4 8 11
4 7
```

**Output 1:**
```text
3
```

**Input 2:**
```text
2 20 2
6 13
5 8
```

**Output 2:**
```text
3
```

**Input 3:**
```text
1 10 1
3
2 4
```

**Output 3:**
```text
-1
```
