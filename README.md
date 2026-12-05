# CSAPP Labs

Self-study implementations of selected laboratory assignments from *Computer Systems: A Programmer's Perspective, Third Edition (CSAPP)*.

This repository focuses on computer systems fundamentals, low-level performance optimization, memory efficiency, and systems programming, with an emphasis on reproducible benchmarks and quantitative performance analysis.

## Labs

| Lab | Status | Focus |
| --- | --- | --- |
| [Performance Lab](./performance-lab/) | Completed | Loop optimization, cache locality, blocking, CPE analysis |
| [Cache Lab](./cache-lab/) | Completed | Cache simulation, memory access patterns, cache-aware optimization |
| Malloc Lab | Planned | Dynamic memory allocation, fragmentation, allocator performance |
| Proxy Lab | Planned | Network programming, concurrency, synchronization |

## Goals

- Understand computer architecture and operating system fundamentals.
- Practice low-level performance optimization.
- Develop cache-friendly and memory-efficient programs.
- Build reproducible benchmarks and evaluate optimization results.
- Analyze program performance using Linux perf and assembly.
- Develop practical skills in systems and concurrent programming.

## Methodology

Each lab follows an incremental development workflow:

1. Establish a correct baseline implementation.
2. Identify performance bottlenecks.
3. Propose and implement improvements incrementally.
4. Verify correctness and measure performance.
5. Preserve benchmark results and document optimization decisions.

Where applicable, individual lab directories contain implementation details, benchmark environments, raw measurement results, and performance analysis.

## References

- [CSAPP Official Website](https://csapp.cs.cmu.edu/)
- [CSAPP Laboratory Assignments](https://csapp.cs.cmu.edu/3e/labs.html)

The original lab materials belong to their respective copyright holders.