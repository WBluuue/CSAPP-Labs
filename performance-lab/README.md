# CSAPP Performance Lab

## Overview

An implementation and experimental study of the CSAPP Performance Lab, focusing on cache locality, memory access patterns, redundant computation elimination, and instruction-level parallelism.

## Optimization Techniques

### Rotate

- Loop interchange
- Cache blocking
- Block size tuning
- Incremental indexing
- Loop unrolling
- Adaptive block size dispatch

The final implementation selects different block sizes according to the image dimension.

| Image dimension | Block size |
|---|---:|
| dim <= 128 | 64 |
| 128 < dim <= 512 | 32 |
| dim > 512 | 16 |

### Smooth

- Boundary specialization
- Constant division optimization
- Fixed neighborhood unrolling
- Sliding window
- Column sum reuse
- Recursive dependency chain elimination

The final implementation reuses intermediate column sums, reducing redundant pixel loads and arithmetic operations without allocating additional buffers.

## Benchmark Results

The local comparisons use the five paired runs in [the final comparison log](benchmarks/final-comparison.txt).

### Rotate

![Image rotation CPE by dimension for the local naive and optimized kernels, with a 3.01× overall local speedup.](../assets/charts/rotation-cpe.svg)

| Dimension | Naive CPE | Optimized CPE | Speedup |
|---:|---:|---:|---:|
| 64 | 1.0 | 0.6 | 1.67x |
| 128 | 1.1 | 0.6 | 1.83x |
| 256 | 3.0 | 0.6 | 5.00x |
| 512 | 4.0 | 0.9 | 4.44x |
| 1024 | 5.4 | 1.1 | 4.91x |

### Smooth

![Image smoothing CPE by dimension for the local naive and optimized kernels, with a 4.47× overall local speedup.](../assets/charts/smoothing-cpe.svg)

| Dimension | Naive CPE | Optimized CPE | Speedup |
|---:|---:|---:|---:|
| 32 | 23.2 | 6.7 | 3.46x |
| 64 | 23.8 | 5.6 | 4.25x |
| 128 | 23.9 | 5.0 | 4.78x |
| 256 | 23.6 | 4.9 | 4.82x |
| 512 | 24.0 | 4.8 | 5.00x |

### Overall Performance

| Kernel | Local speedup | CPE reduction | Historical autograder speedup |
|---|---:|---:|---:|
| Rotate | 3.01x | 66.7% | 58.9 |
| Smooth | 4.47x | 77.6% | 133.0 |

All performance results were collected without sanitizer instrumentation.

Per-dimension CPE values are medians of five runs. For the overall local speedup, divide the optimized kernel's driver-reported geometric-mean speedup by the local naive kernel's value in the same run, then take the median of the five ratios. The common historical reference cancels in each ratio. The overall CPE reduction is `1 − 1 / local speedup`.

Historical autograder speedups are medians from [the separate autograder runs](benchmarks/final-autograder.txt), using the reference CPEs supplied by the original lab.

### Optimization Progression

![Local speedup for recorded rotation and smoothing optimization stages. Four-way rotation unrolling and unrolled smoothing regress from their preceding stages.](../assets/charts/optimization-progression.svg)

Rotation uses [the adaptive block-size experiment](benchmarks/rotate-dispatch.txt), and smoothing uses [the column-sum reuse experiment](benchmarks/smooth-v4.txt). Each panel uses five runs in which the variants and their named naive baseline were measured together. The logs also record the working entry points, which forward to those same naive implementations.

In these runs, four-way rotation unrolling trailed blocked incremental indexing, and smoothing's unrolled interior trailed boundary specialization. The recorded block-size sweep includes every tested block size.

## Experimental Findings

- Cache locality significantly affects the performance of image rotation.
- The optimal block size depends on the workload and hardware.
- Manual loop unrolling does not necessarily improve performance.
- Boundary specialization enables more efficient hot-path computation.
- Reusing intermediate results reduces redundant memory accesses and arithmetic operations.
- Reducing recursive dependencies can improve opportunities for instruction-level parallelism.
- Optimization decisions should be based on measurement rather than source-level intuition.

## Correctness and Memory Safety

- [x] Official driver correctness tests
- [x] Autograder correctness tests
- [x] AddressSanitizer (ASan)
- [x] UndefinedBehaviorSanitizer (UBSan)

All 19 registered kernel entries passed the executed correctness and sanitizer tests.

The legacy timing framework encountered uninitialized cache-buffer reads and a timer compensation calibration stall during sanitizer testing.

These issues were bypassed by disabling cache clearing and timer compensation in a temporary driver copy. The original benchmark framework was preserved.

## Benchmark Environment

- Operating system: Arch Linux
- Compiler: GCC
- Compilation flags: `-Wall -O2 -m32`
- CPU affinity: logical CPU 2
- Benchmark repetitions: 5
- Metric: CPE reported by the original driver

The legacy timing framework occasionally produced anomalous measurements during earlier experiments. Final results use median statistics, and all raw benchmark logs are retained.

## Build and Run

```bash
cd handout
make clean && make

taskset -c 2 ./driver
taskset -c 2 ./driver -g
```

## Project Structure

```text
performance-lab/
├── handout/
├── benchmarks/
└── README.md
```

The `benchmarks/` directory contains intermediate experiments and final performance measurements, including unsuccessful optimization attempts.
