# Chromatic Cascade

## Problem Statement

You have an array $a$ of $n$ positive integers and two parameters $k$ and $c$.

Initially, element at position $1$ (1-indexed) has color $1$, and all other elements are colorless (color $0$).

The array undergoes a **cascade process** that repeats until no changes occur:

For each pair of positions $(i, j)$ where $1 \le i < j \le n$:
- If position $i$ has a non-zero color and position $j$ is colorless (color $0$)
- AND $\gcd(a_i, a_j) > 1$
- AND $(i + j) \mod k \le c$

Then position $j$ receives color equal to $(\text{color of } i) + \gcd(a_i, a_j) \mod (10^9 + 7)$

If multiple positions could color position $j$ in the same round, use the one with the **smallest index $i$**.

After the cascade process stabilizes, output the sum of all colors modulo $10^9 + 7$.

## Input

The first line contains three integers $n$, $k$, and $c$ ($1 \le n \le 2 \cdot 10^5$, $1 \le k \le n$, $0 \le c < k$).

The second line contains $n$ integers $a_1, a_2, \ldots, a_n$ ($1 \le a_i \le 10^6$).

## Output

Print a single integer — the sum of all colors after the cascade stabilizes, modulo $10^9 + 7$.

## Examples

### Example 1

**Input:**
```
5 3 1
6 4 9 8 12
```

**Output:**
```
22
```

### Example 2

**Input:**
```
4 2 0
2 3 5 7
```

**Output:**
```
1
```

### Example 3

**Input:**
```
3 1 0
6 6 6
```

**Output:**
```
15
```

## Constraints

- $1 \le n \le 2 \cdot 10^5$
- $1 \le k \le n$
- $0 \le c < k$
- $1 \le a_i \le 10^6$

## Note

The cascade process is guaranteed to terminate since each position can only be colored once.