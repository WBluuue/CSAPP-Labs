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

| Matrix | Baseline Misses | Optimized Misses | Reduction |
|---|---:|---:|---:|
| 32 × 32 | 1184 | 288 | 75.68% |
| 64 × 64 | 4724 | 1228 | 74.01% |
| 61 × 67 | 4424 | 1951 | 55.90% |

Score: **26/26**

**Total automated score: 53/53**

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

The original grading script requires Python 2. All individual tests were successfully executed on Arch Linux using GCC and Valgrind 3.25.1.

Cache miss counts are measured using the official simulated cache configuration, rather than physical CPU performance counters.

## Reference

[CSAPP Official Labs](https://csapp.cs.cmu.edu/3e/labs.html)