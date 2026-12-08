# Cyclic Topsort

You are given a directed graph with $N$ vertices, numbered from $0$ to $N-1$, and $M$ edges, numbered from $0$ to $M-1$.
Edge $i$ goes **from** vertex $U[i]$ **to** vertex $V[i]$.
The graph may contain self-loops (edges with $U[i] = V[i]$) and multiple edges between the same pair of vertices.

A sequence $a_0, a_1, \ldots, a_{l-1}$ of **distinct** vertices is called *valid* if the following condition holds:

* for every index $i$ with $1 \le i \le l-1$ and for every edge going from some vertex $v$ to vertex $a_i$,
  vertex $v$ appears earlier in the sequence, that is, $v = a_j$ for some $j < i$.

Note that there is no condition on the first element $a_0$.

Your task is to find the maximum possible length $l$ of a valid sequence.

## Implementation details

You should implement the following procedure:

```
int longest_sequence(int N, int M, std::vector<int> U, std::vector<int> V)
```

* $N$: the number of vertices.
* $M$: the number of edges.
* $U$, $V$: arrays of length $M$; edge $i$ goes from $U[i]$ to $V[i]$.
* The procedure should return the maximum length of a valid sequence.
* This procedure is called exactly once for each test case.

## Examples

### Example 1

```
longest_sequence(5, 0, [], [])
```

There are no edges, so every ordering of all vertices is valid, for example $0, 1, 2, 3, 4$.
The procedure should return $5$.

### Example 2

```
longest_sequence(5, 5, [0, 2, 1, 2, 4], [1, 1, 3, 4, 2])
```

The edges are $0 \to 1$, $2 \to 1$, $1 \to 3$, $2 \to 4$ and $4 \to 2$.
The sequence $2, 4, 0, 1, 3$ is valid:

* $a_0 = 2$ has no condition;
* the only edge entering $4$ comes from $2$, which appears before it;
* no edge enters $0$;
* the edges entering $1$ come from $0$ and $2$, which both appear before it;
* the only edge entering $3$ comes from $1$, which appears before it.

The procedure should return $5$.

### Example 3

```
longest_sequence(3, 3, [0, 1, 2], [0, 1, 2])
```

Every vertex has a self-loop. A vertex with a self-loop can only be the first element of a valid sequence,
so the longest valid sequences are $\{0\}$, $\{1\}$ and $\{2\}$.
The procedure should return $1$.

## Constraints

* $2 \le N \le 300\,000$
* $0 \le M \le 300\,000$
* $0 \le U[i], V[i] \le N - 1$ for each $i$ such that $0 \le i \le M - 1$

## Subtasks

| Subtask | Score | Additional constraints |
|:-------:|:-----:|:-----------------------|
| 1 | 5  | $N \le 8$ |
| 2 | 8  | Every vertex has **at most one outgoing** edge. |
| 3 | 12 | Every vertex has **at most one incoming** edge. |
| 4 | 17 | $N \le 3\,000$, $M \le 3\,000$ |
| 5 | 20 | The only cycles in the graph are self-loops, that is, after removing all self-loops the graph is acyclic. |
| 6 | 38 | No additional constraints. |

(A self-loop counts both as an outgoing and as an incoming edge of its vertex.)

## Sample grader

The sample grader reads the input in the following format:

* line $1$: $\;N \;\; M$
* line $2 + i$ ($0 \le i \le M-1$): $\;U[i] \;\; V[i]$

The sample grader prints a single line containing the return value of `longest_sequence`.

## Limits

* Time limit: 1.5 seconds
* Memory limit: 256 MiB
