# 01 · Sorting with minimal memory reads

A sorting algorithm designed for a specific dataset (`data.csv`: 100 arrays of 1000 integers) with one precise goal: **minimizing the number of array reads** (`ct_read`). Reading a variable costs 0, reading an array element costs 1.

Project constraints: do not use the sorting algorithms covered in class (except for the merge function), and beat the reference quicksort.

## Idea

The algorithm exploits the structure of the data instead of treating it as generic input:

1. **Split**: the array is divided into two halves.
2. **Local sorting with fixed-gap Shell sort**:
   - the left half, which is almost sorted, is sorted in **ascending** order with gaps `{5, 1}`;
   - the right half, which is noisier, is sorted in **descending** order with gaps `{9, 4, 1}`.
3. **Bitonic merge**: the two halves form a bitonic sequence, so they are merged by reading from both ends (`i` from the start, `j` from the end) and always taking the smaller value.
4. **No final copy**: instead of copying the output buffer back into the original array, the pointers are swapped. This saves a full scan (~1000 reads).

Every value read is kept in a local variable, so the same element is never read twice.

## Results

Reads per 1000-element array, over 100 tests:

| Min | Average | Max |
|---|---|---|
| 10 269 | 10 505.5 | 10 854 |

The gaps are tuned for this dataset: performance changes on data with a different distribution.

## Running

```bash
g++ -std=c++17 -O2 task.cpp -o task
./task          # prints the reads of each test and the final statistics
./task -v       # also prints the arrays before and after sorting
```

`algo.cpp` collects the other algorithms tried during development (heap sort, smooth sort, radix sort, k-way merge, ...).

Authors: Stevan Music, Gregorio Maria Vallé.
