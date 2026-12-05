# CSAPP Labs

Selected self-study laboratory assignments from
*Computer Systems: A Programmer's Perspective, Third Edition (CSAPP)*.

This repository focuses on computer architecture, memory hierarchy,
cache-aware algorithms, and low-level performance optimization,
with an emphasis on reproducible benchmarks and quantitative analysis.

## Completed Labs

| Lab | Focus | Status |
| --- | --- | --- |
| [Performance Lab](./performance-lab/) | Loop optimization, blocking, unrolling, cache locality, CPE analysis | Completed |
| [Cache Lab](./cache-lab/) | Cache simulation, LRU replacement, cache-aware matrix transpose | Completed |

## Highlights

### Performance Lab

- Loop interchange, blocking, and loop unrolling.
- Cache-aware optimization of image rotation and smoothing.
- Incremental performance evaluation using CPE and execution time.
- Correctness verification and reproducible benchmarks.

### Cache Lab

- Implementation of an LRU-based cache simulator.
- Analysis of cache hits, misses, and evictions.
- Cache-aware matrix transpose optimization.
- Evaluation of memory access patterns and cache conflicts.

## Methodology

Each lab follows an incremental optimization workflow:

1. Establish a correct baseline implementation.
2. Measure performance and identify bottlenecks.
3. Formulate optimization hypotheses.
4. Implement and evaluate improvements.
5. Verify correctness and document performance trade-offs.

Individual lab directories contain implementation details,
benchmark commands, measurement results, and performance analysis.

## Environment

- Linux (Arch Linux)
- GCC / G++
- GNU Make
- Linux perf
- hyperfine
- AddressSanitizer and UndefinedBehaviorSanitizer

## Scope

This repository intentionally focuses on selected performance-oriented
CSAPP labs rather than covering every laboratory assignment.

Related topics are explored separately:

- Memory allocation: Modern C++ Container Lab and Pool Allocator.
- Networking and concurrency: Stanford CS144 and subsequent
  high-performance networking projects.

## References

- [CSAPP Official Website](https://csapp.cs.cmu.edu/)
- [CSAPP Laboratory Assignments](https://csapp.cs.cmu.edu/3e/labs.html)
- [Stanford CS144](https://cs144.github.io/)

The original laboratory materials belong to their respective
copyright holders.