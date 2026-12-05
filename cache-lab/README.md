# CSAPP Cache Lab

## Overview

Implementation of the CSAPP Cache Lab, including an LRU cache simulator and cache-aware matrix transpose optimization.

## Implementation

- Configurable cache simulator with LRU replacement.
- Cache hit, miss, and eviction tracking.
- Blocked matrix transpose.
- Register-based temporary storage.
- Sub-block rearrangement to reduce cache conflicts.

## Results

### Part A: Cache Simulator

All eight official test cases passed.

Score: **27/27**

### Part B: Matrix Transpose

![Simulated misses for the simple row-wise transpose and the optimized implementation, with reductions of 75.68%, 74.01%, and 55.90%.](../assets/charts/transpose-cache-misses.svg)

| Matrix | Baseline Misses | Optimized Misses | Reduction |
|---|---:|---:|---:|
| 32 × 32 | 1184 | 288 | 75.68% |
| 64 × 64 | 4724 | 1228 | 74.01% |
| 61 × 67 | 4424 | 1951 | 55.90% |

Score: **26/26** (8 + 8 + 10 points for the three correct transposes).

**Total score based on individual tests: 53/53**

## Build and Test

```bash
cd handout
make
./test-csim
./test-trans -M 32 -N 32
./test-trans -M 64 -N 64
./test-trans -M 61 -N 67
```

## Notes

The original grading script requires Python 2. The total applies [its scoring rules](handout/driver.py) to [the individual test output](benchmarks/individual-tests.txt) collected on Arch Linux using GCC and Valgrind 3.25.1.

The reference cache simulator counts misses from Valgrind Lackey memory traces using `s=5, E=1, b=5` (a 1 KiB direct-mapped cache with 32-byte blocks). The reduction is `(baseline misses − optimized misses) / baseline misses`. These are simulated cache counts.

## Reference

[CSAPP Official Labs](https://csapp.cs.cmu.edu/3e/labs.html)
