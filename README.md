# The first gap in Chen’s Roman domination bound

**An edge joining vertices of different degrees forces a shortfall of at least two.** The path on three vertices attains two. This rules out every such edge when the shortfall is one, and lets us classify that entire level.

[Read the eight-page proof](Roman-gap.pdf) · [Lean source](Roman.lean) · [Build and axiom report](Lean-check.txt) · [Exact counts](counts.txt) · [Release](https://github.com/Fierthraix/roman-domination-gap/releases/tag/v1.0.0)

## The question

In a finite simple graph, assign each vertex 0, 1 or 2. Every 0 must have a neighbor labeled 2. The Roman domination number $\gamma_R$ is the minimum total. To get $G_\delta$, switch adjacency between each pair of distinct vertices of the same **original** degree. Keep the other adjacencies.

For each degree class $C$ the budget is $|C|+\min(3,|C|)$. Define the deficit

$$
D(G)=\sum_C \bigl(|C|+\min(3,|C|)\bigr)-\gamma_R(G)-\gamma_R(G_\delta).
$$

[Chen, Theorem 3 and §8](https://doi.org/10.3390/math14111797) proves the deficit is nonnegative and asks about equality. [ElonSG’s October 2026 argument](https://github.com/the-omega-institute/trureturing/issues/22784) already describes equality and identifies quantitative slack and arbitrary partitions as further directions. We pursue those directions here.

For the three-vertex path, the endpoints form one class and the middle vertex forms another. Its partner is a triangle. Each graph costs 2 and the budget is 6, so $D=2$.

## Main results

| Result | Statement | Lean declaration in `Roman` |
|---|---|---|
| A | If an edge joins unequal degrees, then $D\ge 2$. | `chen_gap` |
| B | $D=1$ exactly when there are no such edges, one class is exceptional and every other class is tight. | `chen_one_below` |
| C | For any partition with adjacency flipped within each block, equality holds exactly when all blocks are tight and the only edges between blocks form a matching among singleton blocks. | `partition_equality` |
| D | Choose crossing edges so that no degree occurs twice. If $a$ pairs touch a class of size at least three and $c$ pairs do not, then $D\ge\max(2a,2c-1)\ge a+c$. | `degree_matching` |

A **tight** class has size at most two, induces a 5-cycle, or induces a perfect matching or its complement. Here the matching is the whole induced graph.

An **exceptional** class has size at least three. Its induced graph or its complement is edgeless, a single cycle of length 6, 7 or 8, or two disjoint cycles of lengths 3 to 5 each. Complements in these definitions are internal to the class.

The key move in A is to put a 2 at the same endpoint in both graphs. In a tight target class, the other endpoint can receive a 1 optimally on each side. The crossing edge lets both 1s become 0s. The proof handles loose classes and small classes separately. The [paper](Roman-gap.pdf) also gives a nine-vertex counterexample to doubling the matching number and derives generating functions for both highest levels.

## Formal scope and prior work

- The main results quantify over finite simple graphs, including empty graphs. `roman_cost_iff` connects the two-set optimization to labelings by `Fin 3`. `budgetEq` connects the sum above to Chen’s corrected expression. `chen_equality` supplies the equality case.
- Lean expresses the cycle conditions by regularity and disjoint closed neighborhoods. In particular `packing_iff` proves the packing criterion on a 2-regular graph. The conversion to the named cycle list, examples, generating functions and enumeration are in the accompanying argument or code.
- The ordinary-complement classifications have precedents in [Chambers et al., Theorem 3.2](https://dwest.web.illinois.edu/pubs/romandom.pdf#page=6) and [Bouchou, Blidia and Chellali, Theorem 18, Case 1](https://doi.org/10.7151/dmgt.2142). The earlier public equality argument is credited above. No priority or independent peer review is claimed.
- **Provenance** — @Fierthraix directed and released the project. OpenAI Codex performed the mathematical research, drafted the proof, wrote the Lean and computational code, and ran the checks. This is an AI-generated formalization.

## Reproduce the proof

The project pins Lean 4.24.0 (`797c613eb9b6d4ec95db23e3e00af9ac6657f24b`) and mathlib v4.24.0 (`f897ebcf72cd16f89ab4577d0c826cd14afaafc7`). In a fresh checkout with Lean and Lake available, run

```sh
lake exe cache get Mathlib.Combinatorics.SimpleGraph.Finite Mathlib.Algebra.Order.BigOperators.Group.Finset
lake build Roman
lake env lean -j1 Roman.lean
```

The [recorded build](Lean-check.txt) used direct Lean with the pinned libraries on Apple Silicon, one worker and a buffered module reader built from the same Lean release to avoid slow memory-mapped I/O. The kernel, elaborator and tactics were unchanged. All 19 audited declarations depend only on `propext`, `Classical.choice` and `Quot.sound`. The file includes its own `#print axioms` commands. No computational results are assumed in the Lean proofs.

## Reproduce the finite audit

With Python 3, a C++17 compiler and `curl`, run

```sh
bash audit.sh
```

The script downloads the [McKay graph6 collections](https://users.cecs.anu.edu.au/~bdm/data/graphs.html) for orders 2–9 and checks their [hashes](graphs.sha256). It adds orders 0 and 1 directly. The [C++ checker](check.cpp) tries every subset of vertices as the set labeled 2. A second search tests every ternary labeling for the degree partition through order 7.

The audit covered 288,267 unlabeled graphs through order 9 and 949,215 graph/partition pairs through order 7, including repetitions under symmetry. It recovered Chen’s 26 equality graphs at orders 3–8. At order 9 it found six equality graphs and 42 at deficit one. Coverage depends on the source collections.

[The coefficient program](coefficients.py) independently derives [the counts through order 50](coefficients.txt) from the classification. Only orders through nine were exhaustively enumerated.

## Citation

@Fierthraix (2026). *The first gap in Chen’s Roman domination bound*. Research note and Lean formalization, [v1.0.0](https://github.com/Fierthraix/roman-domination-gap/releases/tag/v1.0.0). [MIT license](LICENSE). The downloaded graph collections and cited works retain their own terms.
