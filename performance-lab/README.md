# Performance Lab

## Objectives

Optimize two image-processing kernels:

- Rotate
- Smooth

## Optimization Process

- [x] Establish baseline
- [x] Analyze original implementations
- [x] Optimize rotate
  - [x] Loop interchange
  - [x] Cache blocking
  - [x] Block size tuning
  - [x] Incremental indexing
  - [x] Loop unrolling
  - [x] Algorithm dispatch
  - [x] Validate final rotate implementation
- [ ] Optimize smooth
  - [x] Analyze original implementation
  - [x] Establish smooth baseline
  - [x] Boundary specialization
  - [ ] Fixed neighborhood unrolling
  - [ ] Sliding window optimization
  - [ ] Further data reuse
  - [ ] Select final implementation
- [ ] Final correctness validation
- [ ] Compare performance
- [ ] Document results

## Benchmark Environment

- OS: Arch Linux
- Compiler: GCC
- Compiler flags: `-Wall -O2 -m32`
- CPU affinity: CPU 2
- Repetitions: 5
- Metric: CPE (Cycles Per Element)

See [environment details](benchmarks/environment.txt).

## Results

### Rotate Kernel

#### Benchmark Results

Median CPE from five benchmark runs.

| Version | 64 | 128 | 256 | 512 | 1024 |
|---|---:|---:|---:|---:|---:|
| Naive | 0.8 | 1.0 | 3.0 | 3.8 | 5.5 |
| Loop interchange | 0.6 | 0.7 | 1.1 | 1.4 | 2.3 |
| Blocking (16x16) | 0.7 | 0.7 | 0.8 | 0.9 | 1.0 |
| Blocking (32x32) | 0.7 | 0.7 | 0.7 | 0.9 | 1.2 |
| Incremental indexing | 0.7 | 0.7 | 0.7 | 0.9 | 1.1 |
| Loop unrolling | 0.7 | 0.8 | 0.8 | 1.0 | 1.3 |
| Adaptive blocking | 0.6 | 0.6 | 0.6 | 0.9 | 1.0 |
| Final rotate | 0.6 | 0.6 | 0.6 | 0.9 | 1.0 |

#### Final Implementation

Adaptive block size selection:

- dim <= 128: 64x64 blocking
- 128 < dim <= 512: 32x32 blocking
- dim > 512: 16x16 blocking

#### Performance Summary

- Geometric mean speedup: approximately 3.0x
- Maximum measured speedup: approximately 5.5x
- Maximum CPE reduction: approximately 81.8%
- Time complexity: O(n^2)
- Auxiliary space complexity: O(1)

Speedups are relative to the local naive baseline
measured in the preceding benchmark experiment.

#### Findings

- Memory access patterns significantly affect performance.
- Cache blocking reduces cache-line reuse distance.
- The optimal block size depends on the input dimensions.
- Manual indexing and loop unrolling did not outperform
  the best blocked implementation.
- Adaptive blocking provided a modest additional speedup.

#### Raw Benchmark Logs

- [Baseline](benchmarks/baseline.txt)
- [Loop interchange](benchmarks/rotate-v1.txt)
- [Cache blocking](benchmarks/rotate-v2.txt)
- [Block size tuning](benchmarks/rotate-block-size.txt)
- [Loop unrolling](benchmarks/rotate-unroll.txt)
- [Algorithm dispatch](benchmarks/rotate-dispatch.txt)
- [Final implementation](benchmarks/rotate-final.txt)

## Reference

https://csapp.cs.cmu.edu/3e/perflab.pdf