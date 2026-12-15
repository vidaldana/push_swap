*This project has been created as part of the 42 curriculum by danvidal, preynaud.*

# push_swap

## Description

`push_swap` sorts a list of integers using two stacks, `a` and `b`, and a fixed set of eleven operations. The program prints the list of operations that sorts stack `a` in ascending order (smallest on top) and leaves `b` empty. The goal is to use as few operations as possible.

| Operation | Effect |
|---|---|
| `sa` / `sb` / `ss` | swap the first two elements of `a` / `b` / both |
| `pa` / `pb` | move the top of `b` to `a` / the top of `a` to `b` |
| `ra` / `rb` / `rr` | rotate up: the first element becomes the last (`a` / `b` / both) |
| `rra` / `rrb` / `rrr` | rotate down: the last element becomes the first (`a` / `b` / both) |

The program embeds four strategies (simple, medium, complex, adaptive). It measures the **disorder** of the input and, by default, picks the strategy that fits it best. An optional benchmark mode reports the disorder, the strategy used and the operation counts.

## Instructions

### Compilation

```sh
make        # builds ./push_swap
make clean  # removes object files
make fclean # removes object files and the binary
make re     # fclean + all
```

Compiled with `cc -Wall -Wextra -Werror`. No external library is needed.

### Usage

```sh
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <integers>
```

- The first integer is the top of stack `a`.
- Integers can be given as separate arguments or in one quoted string: `./push_swap "3 2 1"`.
- Flags must come **before** the integers. Only one strategy selector is allowed; `--adaptive` is the default.
- `--bench` prints metrics on **stderr** after sorting. Operations are still printed on stdout.
- Without arguments, or with flags only, the program prints nothing.
- On invalid input (non-integer, out of `int` range, duplicate, empty argument, unknown flag), it prints `Error` on stderr and exits with code 1. Nothing is printed on stdout.

### Examples

```sh
$ ./push_swap 2 1 3
sa

$ ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG
OK

$ ./push_swap --bench 4 67 3 87 23 > /dev/null
[bench] disorder: 40.00%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 7
[bench] sa: 1 sb: 0 ss: 0 pa: 2 pb: 2
[bench] ra: 2 rb: 0 rr: 0 rra: 0 rrb: 0 rrr: 0

$ ./push_swap 1 2 two
Error
```

## Algorithms

### Preparation: ranks and disorder

- **Ranks.** After parsing, every value is replaced by its rank, from `0` (smallest) to `n - 1` (largest). All strategies work on ranks, which makes chunks and bits easy to compute and makes negative numbers a non-issue.
- **Disorder.** The disorder is the number of pairs `(i < j)` with `a[i] > a[j]`, divided by the total number of pairs `n(n - 1) / 2`. It is `0` for a sorted stack and `1` for a reversed one. It is measured on the initial stack, before any move.
- **Already sorted input** (disorder `0`, or a single number): no strategy is run, nothing is printed.

All strategies act on the stacks only through one function, `machine_apply`, which applies an operation, prints it and counts it. An operation that has no effect (for example `pa` with `b` empty) is neither printed nor counted.

### Simple, O(n²): insertion with cheapest move

1. One pass over `a`: every rank larger than the last one kept stays in `a` (`ra`); the others go to `b` (`pb`). `a` now holds an increasing sequence.
2. While `b` is not empty, pick the element of `b` that is **cheapest to insert**: rotations to bring it to the top of `b`, plus rotations to bring its target place to the top of `a` (the smallest rank in `a` that is larger than it). Both rotations take the shortest direction. Then `pa`.
3. Rotate the minimum of `a` to the top.

**Bound:** the pass costs `n`; each of at most `n` insertions costs at most `n / 2` rotations plus one `pa`; the final rotation costs at most `n / 2`. Worst case about `n² / 2 + 2n` operations: **O(n²)**. In practice it is far lower, because the cheapest element is chosen each time.

### Medium, O(n√n): chunks

1. Split the ranks into `k` consecutive chunks, with `k = ⌊√n⌋ / 2 − 1` (at least 1). `k` grows like `√n`; the exact factor was tuned by measuring operation counts.
2. For each chunk, scan `a` once: push (`pb`) every element of the chunk, rotate (`ra`) the others. An element from the lower half of the chunk is sent to the bottom of `b` (`rb`, merged into `rr` when `a` must rotate next).
3. Return phase: `b` holds ranks `0` to `size − 1`, so the largest is rank `size − 1`. Bring it to the top by the shortest path and `pa`. If rank `size − 2` is strictly closer to the top, bring it first, then the largest, then `sa`.

**Bound:** phase 2 scans `a` at most `k` times (`≈ n√n / 2` operations). In phase 3, the largest remaining rank always sits in the highest chunk, near the top or the bottom of `b`, so each `pa` costs at most about one chunk size (`≈ 2√n`) of rotations. Total: **O(n√n)**.

### Complex, O(n log n): binary LSD radix

1. `bits` = number of bits needed to write `n − 1`.
2. For each bit, from the least significant: push to `b` every element of `a` whose bit is `0` and rotate the others; then restore the order of `a` by the shortest rotation.
3. On the way back, the next bit is already processed: from `b`, only elements whose next bit is `1` are pushed back to `a`.
4. Finally, push everything left in `b` back to `a`.

**Bound:** each pass touches every element once, plus at most half a stack of restoring rotations, and there are `⌈log2 n⌉` passes: **O(n log n)**. The count barely depends on the input order: 913 operations for 100 numbers, 5765 for 500. Note: each pass costs at least `n`, so the radix needs at least `7 × 100 = 700` operations for 100 numbers.

### Small inputs (n ≤ 5)

The smallest ranks are pushed to `b`, the three largest are sorted in place with at most two operations, then `b` is pushed back. Worst case: 1, 2, 7 and 10 operations for 2, 3, 4 and 5 numbers. It is used by adaptive, medium and complex. A count bounded by a constant belongs to every complexity class, so no target is broken.

### Adaptive

| Disorder | Method | Class |
|---|---|---|
| `n ≤ 5` (any disorder) | small inputs | O(1) |
| `< 0.2` | simple (insertion) | O(n²) |
| `0.2 ≤ d < 0.5` | medium (chunks) | O(n√n) |
| `≥ 0.5` | complex (radix) | O(n log n) |

**Thresholds.** We kept the thresholds of the subject (0.2 and 0.5) because they match how our methods behave:
- With low disorder, most elements are already in order. The first pass of the insertion keeps them in `a`, so only a few elements need to be inserted. On 500 nearly sorted numbers, insertion costs about 3 500 operations at 5 % disorder and about 5 200 at 19 %.
- In the middle range, chunks do not depend on any existing order and stay well below the radix for 100 to 500 numbers.
- With high disorder, there is no order to exploit. The radix gives a cost that depends only on `n` and is guaranteed O(n log n).

**Space.** The stacks are linked lists of `n` nodes: O(n). No strategy allocates extra memory: O(1) additional space. Parsing builds one temporary string and one array of words, both freed before sorting.

**Computation time** (not counted in operations): disorder and ranks are computed in O(n²) comparisons; the insertion recomputes positions in O(n²) per insertion in the worst case. Sorting 500 numbers takes about 0.01 s.

### Measured performance (default mode)

| Input | Average | Worst | Thresholds |
|---|---|---|---|
| 100 random numbers (300 runs) | 753 | 913 | < 2000 ✓, < 1500 ✓, < 700 ✗ |
| 500 random numbers (100 runs) | 5433 | 5765 | < 12000 ✓, < 8000 ✓, < 5500 ✗ |

The "good" level is reached on every run. The "excellent" level for 100 numbers cannot be reached with a binary radix (700 operations minimum), and we chose to keep the radix because it is the method we understand and can defend best.

## Technical choices

- **No libft folder.** We only need ten utility functions (`ft_strlen`, `ft_strdup`, `ft_strncmp`, `ft_substr`, `ft_split`, `ft_memset`, `ft_bzero`, `ft_putchar_fd`, `ft_putstr_fd`, `ft_putnbr_fd`). They are compiled directly as project sources (`utils_*.c`, declared in `utils.h`). No library is built and no `printf` is used.
- **Integers:** signed 32-bit `int` range; an optional sign is accepted; `0` and `-0`, or `7` and `007`, are duplicates.
- **Double operations** (`ss`, `rr`, `rrr`) apply to whichever stack can move, and count once.
- **Bench:** the percentage and the regime are computed with integers only (no math library). In adaptive mode, the class shown is the class of the regime chosen for the input.
- **Errors:** every check happens before sorting, so stdout stays empty on error. All memory is freed on every path (checked with valgrind).

## Contributions

| Part | Files | Author |
|---|---|---|
| Argument parsing and validation, ranks | `parse_flag.c`, `parse_nbr.c`, `parse_args.c` | preynaud |
| Disorder | `disorder.c` | preynaud |
| Complex strategy and small inputs | `sort_complex.c` | preynaud |
| Adaptive strategy | `sort_adaptive.c` | preynaud |
| Program flow and error handling | `main.c`, `error.c` | preynaud |
| Stack machine and output | `machine.c`, `machine_ops.c`, `machine_rev.c`, `emit.c` | danvidal |
| Simple strategy | `sort_simple.c` | danvidal |
| Medium strategy | `sort_medium.c`, `medium_back.c` | danvidal |
| Benchmark mode | `bench.c` | danvidal |
| Utilities and build | `utils_*.c`, `utils.h`, `Makefile` | danvidal |
| Shared header, tests, documentation | `push_swap.h`, `README.md` | both |

Both of us reviewed and tested every part, and can explain all of the code.

## Resources

- [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation)
- [Inversion (discrete mathematics)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)): the basis of the disorder metric
- [Insertion sort](https://en.wikipedia.org/wiki/Insertion_sort)
- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)
- [Bucket sort](https://en.wikipedia.org/wiki/Bucket_sort): the idea behind chunk-based sorting

### Use of AI

Most of the code was written by us. Claude was used for:
- code review
- optimisation suggestions
- test scripts
- writing this README

All code was understood and tested by both of us.
