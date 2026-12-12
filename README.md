# Sorting Algorithm Benchmark

A C11 project that compares six sorting algorithms on randomly generated integer arrays. It records execution times, exports CSV data, and generates comparison charts with Gnuplot.

[![Build and test](https://github.com/hmzabrd/Sort-comparison-using/actions/workflows/ci.yml/badge.svg)](https://github.com/hmzabrd/Sort-comparison-using/actions/workflows/ci.yml)

## Algorithms

- Bubble sort
- Insertion sort
- Selection sort
- Quick sort
- Merge sort
- Heap sort

## Requirements

- GCC or another C11-compatible compiler
- GNU Make
- Gnuplot (optional; required only for chart generation)

## Build and test

```bash
make clean all
make test
```

The test suite checks all six implementations against the C library's `qsort` result using mixed, sorted, reverse-sorted, duplicate, single-element, and empty inputs.

## Run the benchmark

```bash
./benchmark
```

The benchmark uses three repetitions per algorithm and input size. Quadratic algorithms are capped at 100,000 elements; quick, merge, and heap sort are benchmarked up to 10,000,000 elements.

**Note:** Benchmark duration depends heavily on hardware and system load. The largest inputs can take a long time.

## Output

Generated locally:

- `data/results.csv` — combined measurements (`algorithm,n,time_ms`)
- `data/*.dat` — per-algorithm measurements
- `graphs/*.png` — Gnuplot charts

The generated data and graphs are not committed by default.

## Complexity reference

| Algorithm | Best | Average | Worst | Extra space |
|---|---:|---:|---:|---:|
| Bubble | O(n²) | O(n²) | O(n²) | O(1) |
| Insertion | O(n) | O(n²) | O(n²) | O(1) |
| Selection | O(n²) | O(n²) | O(n²) | O(1) |
| Quick | O(n log n) | O(n log n) | O(n²) | O(log n) average |
| Merge | O(n log n) | O(n log n) | O(n log n) | O(n) |
| Heap | O(n log n) | O(n log n) | O(n log n) | O(1) |

Measured results are experimental and should be interpreted as trends, not universal performance guarantees.

## Project structure

```text
.
├── benchmark.c
├── generate.c
├── generate.h
├── sort.c
├── sort.h
├── tests/
│   └── test_sort.c
├── .github/workflows/ci.yml
├── Makefile
└── plot.gnu
```

## License

No license file is currently included. Contact the author before reusing or redistributing this project.
