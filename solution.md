# Solution Explanation: Chromatic Cascade

## Overview

This problem requires simulating a cascade process efficiently. The naive approach of checking all pairs in each round would be O(n³) in the worst case, which is too slow for n = 2×10⁵.

## Key Observations

### Observation 1: Each Position Colors At Most Once

Once a position receives a color, it keeps that color forever. This means the total number of "coloring events" is at most n-1.

### Observation 2: BFS-like Structure

The cascade process naturally forms a BFS from position 1. Each newly colored position becomes a source for future cascades.

### Observation 3: Efficient GCD Checking

Instead of checking all pairs, we can use the following approach:
- Precompute the smallest prime factor (SPF) for all numbers up to 10⁶
- For each number, find its prime factors
- Group positions by their prime factors
- When a position becomes colored, only check positions sharing at least one prime factor

### Observation 4: Resonance Condition

The condition (i + j) mod k ≤ c can be preprocessed. For a fixed i, the valid j values form arithmetic progressions modulo k.

## Algorithm

1. **Preprocessing:**
   - Compute SPF using Sieve of Eratosthenes
   - For each position, compute prime factors of a[i]
   - Create a map: prime → list of positions having that prime as a factor

2. **BFS Simulation:**
   - Start with position 1 in the queue with color 1
   - For each position i dequeued:
     - For each prime p dividing a[i]:
       - For each position j in the list for prime p where j > i:
         - If j is uncolored AND (i + j) % k ≤ c:
           - Color j with (color[i] + gcd(a[i], a[j])) mod (10⁹+7)
           - Add j to the queue
           - Remove j from all prime lists (to avoid reprocessing)

3. **Final Answer:**
   - Sum all colors modulo 10⁹+7

## Complexity Analysis

- **Preprocessing:** O(A log log A) for SPF sieve where A = max(a[i])
- **Prime factorization:** O(n × log A) total
- **BFS:** Each position is processed once. Each position is removed from prime lists once.

**Overall:** O(n × d × log A) ≈ O(n log A) which is efficient enough.

## Edge Cases

1. **k = 1, c = 0:** All pairs satisfy the resonance condition
2. **All coprime elements:** Only position 1 is colored
3. **All same elements:** Forms a chain/tree of cascades
4. **Large GCD values:** Need modular arithmetic throughout