# Cyclic Topsort (`topsort`) — TPS task package

IOI-style (function + grader) version of the problem "Cyclic Topsort".

* Statement: `statement/index.md` (English), `statement/index-fa.md` (Persian),
  PDFs `statement/statement-en.pdf`, `statement/statement-fa.pdf` (rebuild: `statement/build_pdf.sh`).
* Interface: `int longest_sequence(int N, int M, std::vector<int> U, std::vector<int> V)`, vertices are 0-indexed.
* Limits (chosen by us): **N, M ≤ 300 000, time limit 1.5 s, memory limit 256 MiB**.
* CMS package for manual upload: `cms_upload/`, guide (Persian): `CMS_UPLOAD_GUIDE.md`.

## Solution

A sequence is valid iff `a_0` is arbitrary and every later vertex has all its in-neighbours earlier.

1. **R0.** Vertices whose predecessors can all be placed without any help (Kahn's algorithm from the
   in-degree-0 vertices) can always be appended, whatever `a_0` is. Let `R0` be this set; it is part of
   every maximal sequence. Every remaining vertex has a remaining predecessor.
2. **D(s).** For a start `s` outside `R0`, the vertices that can be appended are exactly the Kahn
   closure `D(s)` of `{s}` in the remaining graph. Answer = `|R0| + max_s |D(s)|`.
3. `v ∈ D(s)` iff every infinite backward walk from `v` passes through `s` (a "dominator" relation
   where cycles play the role of the root). From this: if `D(s) ∩ D(t) ≠ ∅` then one contains the other
   (**laminar family**), and `t ∈ D(s) ⇒ D(t) ⊆ D(s)`.
4. So run Kahn from candidate starts, **skipping vertices already covered** by an earlier run. With a
   random order, a vertex is re-explored only by "record" ancestors, i.e. expected `O(log N)` times:
   expected `O((N+M) log N)`. The model additionally
   * processes SCCs of the remaining graph in topological order (Kosaraju), random inside an SCC —
     a dominating start in an upstream SCC is then always processed first, so in practice it is linear;
   * never starts from a vertex whose only (distinct) predecessor is `p ≠ v` (`D(v) ⊆ D(p)`); pure cycles
     of such vertices are handled by walking up to the cycle.

`correct_merge.cpp` is an independent deterministic solution: contract a super-node into its unique
external predecessor super-node (small-to-large sets), a super-node with an internal edge into its
representative becomes a permanent root; the answer is `|R0|` + the largest super-node.

## Subtasks

| # | Score | Constraints | Intended idea |
|---|---|---|---|
| 1 | 5  | N ≤ 8 | exhaustive search |
| 2 | 8  | out-degree ≤ 1 | R0 + largest cycle |
| 3 | 12 | in-degree ≤ 1 | R0 + largest (weak) component of the rest |
| 4 | 17 | N, M ≤ 3000 | try every first element, Kahn each time: O(N(N+M)) |
| 5 | 20 | only self-loops are cycles | dominator tree of a DAG (LCA in topological order), loop vertices are roots |
| 6 | 38 | — | laminar D-sets, skip covered starts (random / SCC order) |

## Solutions and expected verdicts (`solutions.json`)

C = correct, W = wrong answer, T = time limit.

| Solution | samples | 1 | 2 | 3 | 4 | 5 | 6 | Score | Description |
|---|---|---|---|---|---|---|---|---|---|
| model.cpp | C | C | C | C | C | C | C | 100 | model |
| correct_merge.cpp | C | C | C | C | C | C | C | 100 | deterministic super-node contraction |
| correct_random.cpp | C | C | C | C | C | C | C | 100 | pure random-order version |
| brute.cpp | C | C | T | T | T | T | T | 5 | exhaustive DFS |
| naive_all.cpp | C | C | T | T | C | T | T | 22 | Kahn from every vertex |
| reset_each_run.cpp | C | C | T | T | C | T | T | 22 | model idea but O(N) reset per start |
| index_skip.cpp | C | C | C | T | C | T | T | 30 | skip covered, index order (quadratic on deep chains) |
| uniq_skip.cpp | C | C | C | C | C | T | T | 42 | + unique-predecessor pruning, index order (quadratic on diamond chains) |
| wcc.cpp | C | W | C | C | W | W | W | 20 | R0 + largest weak component |
| scc.cpp | W | W | C | W | W | W | W | 8 | R0 + largest SCC |
| dag_dom.cpp | W | W | W | W | W | C | W | 20 | DAG dominator tree (subtask 5) |
| uniq_tree.cpp | C | W | C | C | W | W | W | 20 | only unique-predecessor propagation |
| scc_source.cpp | C | W | C | C | W | W | W | 20 | start only from source SCCs |
| random_starts.cpp | C | C | W | W | W | W | W | 5 | only 10 random starts |
| greedy_maxout.cpp | C | W | W | W | W | W | W | 0 | start at max out-degree vertex |
| multi_bug.cpp | C | W | C | C | W | W | W | 20 | distinct-predecessor count, per-edge decrement |
| r0_offbyone.cpp | C | W | W | W | W | W | W | 0 | off-by-one: vertex N-1 never seeded |
| noloop.cpp | W | W | W | W | W | W | W | 0 | ignores self-loops |
| no_r0.cpp | W | W | W | W | W | W | W | 0 | forgets the R0 part |
| r0_plus_one.cpp | W | W | W | W | W | W | W | 0 | R0 + 1 |

(The answer is at most N ≤ 3·10^5, so integer overflow is not a possible bug here.)

## Tests

`gen/gen.cpp` (testlib, `gen <kind> key=value ...`): `rand`, `dom` (rich dominance structure with
R0 prefix, local predecessors, optional back edges / 2-cycles / inner self-loops / multi-edges),
`func` (out-degree ≤ 1), `inforest` (in-degree ≤ 1), `diamond` (chain of diamonds), `path`, `star`,
`cycloops`; `perm=rev` gives the deepest vertex the smallest label (kills index-order starts),
`srclast=1` moves a source to label N-1. 93 tests; smaller subtasks are included in larger ones.
`validator/validator.cpp --group subtaskK` checks the global and per-subtask constraints.

## Verification (all passing)

```bash
tps gen                              # generate + validate all tests
tps invoke solution/<sol>.cpp        # per solution
python3 tools/check_solutions.py     # all solutions, verdict per subtask vs solutions.json
tools/stress.sh 2000 12              # model / correct_merge / correct_random vs bitmask brute force
python3 tools/make_cms.py            # build cms_upload/
python3 cms_upload/verify_regex.py   # GroupMin regexes select exactly the intended tests
```

Measured here: model ≤ 0.25 s on every test (TL 1.5 s); every slow solution is killed at
3.5 s (> 2×TL) on at least one test of each subtask it must fail.
