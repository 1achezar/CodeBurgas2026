# CODE@BURGAS 2026 — Solutions (Group A)

My C++ competition solutions from **CODE@BURGAS 2026** (May 2026, Burgas), **Group A (Grades 10–12)**.

- **Result:** 🥈 **2nd Place** — **300 / 400 points** (`20 + 80 + 100 + 100`)
- **Author:** Lachezar Panayotov ([@1achezar](https://github.com/1achezar)) — PPMG "Acad. Nikola Obreshkov" – Burgas

## Problems & Approaches

| Problem | File | Score | Algorithmic Approach |
| :--- | :--- | :--- | :--- |
| Problem A | [problemA.cpp](problemA.cpp) | 20 / 100 | Backtracking / DFS over candidate candy sequences within budget `B` and time window `\|t_a - t_b\| <= D`, tracking adjacency/cycle (`P1`, `P2`) and color-pair (`P3`) penalties |
| Problem B | [problemB.cpp](problemB.cpp) | 80 / 100 | Time-expanded Dijkstra (`min_travel[phase][src][dst]` for periodic edge windows `[L, R]` mod `K`), bitmask TSP DP (`tsp[mask][u]`), and subset-enumeration DP for minimum capacity-constrained trips |
| Problem C | [problemC.cpp](problemC.cpp) | 100 / 100 | 2D spatial grid hashing (`50 × 50` cells across 6 levels) with expanding Chebyshev ring search and lower-bound distance pruning for dynamic `ADD` / `DEL` / `QUERY` spatio-temporal K-nearest-neighbor queries |
| Problem D | [problemD.cpp](problemD.cpp) | 100 / 100 | Branch-and-bound DFS with suffix upper-bound pruning (`suffix_val + suffix_bonus`) for weight- and count-constrained item selection with pairwise conflicts and multi-item bonus groups |

## Build & Run

Compile any solution with `g++` (C++17 or newer):

```bash
g++ -O2 -std=c++17 problemC.cpp -o problemC
./problemC
```
