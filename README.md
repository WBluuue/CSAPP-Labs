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

## Key Results

| Lab | Measured improvement |
| --- | --- |
| [Performance Lab benchmarks](./performance-lab/README.md#benchmark-results) | **3.01×** rotation speedup and **4.47×** smoothing speedup over the local naive kernels, based on five paired runs. |
| [Cache Lab transpose results](./cache-lab/README.md#part-b-matrix-transpose) | **75.68%**, **74.01%**, and **55.90%** fewer simulated cache misses for 32×32, 64×64, and 61×67 matrices, respectively. |

![Median image smoothing CPE for the local naive and optimized kernels at five image sizes, with a 4.47× overall local speedup.](./assets/charts/smoothing-cpe.svg)

![Simulated matrix transpose misses fell from 1,184 to 288, 4,724 to 1,228, and 4,424 to 1,951 for the three tested sizes.](./assets/charts/transpose-cache-misses.svg)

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

### Regenerate the charts

The generator uses Python 3 and Matplotlib. From the repository root,
create an isolated environment and regenerate the SVGs from the recorded logs.

```bash
python3 -m venv /tmp/csapp-charts-venv
/tmp/csapp-charts-venv/bin/python -m pip install matplotlib==3.10.8
/tmp/csapp-charts-venv/bin/python scripts/generate_charts.py
```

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
