*This project has been created as part of the 42 curriculum by jorgferr, luisdos.*

# Push_swap

## Description

Push_swap is a C program that sorts unique signed integers using two stacks and
a limited set of operations. The first number starts at the top of stack A, and
stack B starts empty. The program prints a sequence of moves that leaves A in
ascending order, with the smallest number on top, and B empty. The objective is
to minimize the number of moves.

Both stacks are doubly linked lists with pointers to their top and bottom nodes.
This lets each push, swap, or rotation update the stack in constant time.

| Operation | Commands | Effect |
| --- | --- | --- |
| Swap | `sa`, `sb`, `ss` | Swap the top two elements of A, B, or both. |
| Push | `pa`, `pb` | Move the top element from B to A or from A to B, respectively. |
| Rotate | `ra`, `rb`, `rr` | Move the top element to the bottom of A, B, or both. |
| Reverse rotate | `rra`, `rrb`, `rrr` | Move the bottom element to the top of A, B, or both. |

## Instructions

Run `make` from the repository root. The build compiles the bundled Libft and
`ft_printf` into `libftprintf.a`, then links it into `push_swap`. Use `make clean`
to remove object files, `make fclean` to also remove built binaries and archives,
or `make re` to rebuild from scratch.

```sh
make
./push_swap 4 -2 9 1 7 3
./push_swap --medium --bench 4 -2 9 1 7 3
```

Pass each integer as a separate argument and place flags before the numbers.
The strategy flags are `--simple`, `--medium`, `--complex`, and `--adaptive`.
Adaptive mode is the default.

Each move is printed on its own line to standard output. With `--bench`, standard
error also shows the initial disorder as a percentage with two decimals, the
requested strategy and selected complexity class, the total move count, and
the count for each operation. To replay the moves with the supplied Linux checker,
place the checker in the working directory and run:

```sh
./push_swap --complex 4 -2 9 1 7 3 | ./checker_linux 4 -2 9 1 7 3
```

An invalid integer, a value outside the `int` range, a duplicate numeric value,
or an unknown flag produces `Error` on standard error and an exit status of
`1`. For example, `3` and `003` count as duplicates. Running with no arguments
exits successfully with empty output.

## Sorting strategies

The bounds below measure **emitted Push_swap operations**. The C program also
uses quadratic pairwise scans to check for duplicates, compute disorder, and
assign ranks where needed. The two stacks store `O(n)` nodes in total and
reuse those nodes throughout sorting. Each strategy uses `O(1)` extra working
space beyond the stacks and their node fields.

### Simple — minimum extraction

This adaptation of selection sort repeatedly finds the smallest value in A,
rotates in the shorter direction to bring it to the top, and pushes it to B.
Pushing the values back from B puts the smallest value at the top of A. This
gives a straightforward baseline. Each of the `n` extractions can take
`O(n)` rotations, and returning the values costs `n` pushes, for a total of
**O(n²)** operations.

### Medium — rank-based chunks

The algorithm assigns ranks from `0` to `n - 1` and processes consecutive
ranges of up to `3 × floor(√n)` ranks. It rotates A to find values in the
current range, pushes them to B, and rotates B after pushing ranks from the
lower half of the chunk when B has more than one element. This places the two
halves near opposite ends of B. On the way back, it normally extracts the
largest remaining rank. It can extract the second-largest first when doing
so saves moves after accounting for a final `sa`.

There are `O(√n)` chunks, and finding the members of each chunk takes at most
one pass through A. During reinsertion, the active chunk occupies consecutive
positions in B's cyclic order, so the shorter rotation to the next target costs
`O(√n)` moves. The same bound holds when an extraction pair spans neighboring
chunks. These two phases give **O(n√n)** operations.

### Complex — binary LSD radix sort

Radix sort works on the ranks so that negative and positive input values can
share the same non-negative key range. It processes each rank from its least
significant bit upward. Each pass rotates the ranks with a `1` bit in A and
pushes ranks with a `0` bit to B. Between passes, the algorithm uses the next bit
to return some ranks from B early and keep the others there for the next pass.
It pushes the remaining ranks from B back to A at the end. There are
`O(log n)` bits in the rank range and at most `O(n)` moves per pass, giving
**O(n log n)** operations.

### Adaptive — disorder-based selection

Before any move, the program divides the number of inversions (pairs in which
the earlier value is larger) by the total number of pairs. For distinct
values, sorted input has disorder `0` and reverse-sorted input of at least two
elements has disorder `1`. Inputs with fewer than two elements use `0`.

| Initial disorder `d` | Selected method | Move bound |
| --- | --- | --- |
| `d < 0.20` | Simple | O(n²) |
| `0.20 ≤ d < 0.50` | Medium | O(n√n) |
| `d ≥ 0.50` | Complex | O(n log n) |

The thresholds follow the three regimes defined by the project subject.
Below 20% inversions, the program uses minimum extraction as its baseline.
Between 20% and 50%, grouping ranks lets it limit the distance of each rotation
during reinsertion. From 50% onward, radix gives a tighter bound that depends on
the number of rank bits. The selection itself emits no moves, so each regime
inherits the bound of its selected method.

Already sorted inputs emit no moves. A dedicated routine handles unsorted
stacks of up to three elements in every mode, and adaptive mode extends that
routine to four and five elements.

## Contributions

- **jorgferr** set up the project header and Makefile, implemented swaps and
  pushes, and worked on the disorder metric and the simple and medium strategies.
- **luisdos** implemented argument validation and option parsing, stack
  initialization and cleanup, rotations and reverse rotations, adaptive
  selection, and benchmark reporting. He also optimized the medium and radix
  strategies and added the dedicated small-stack routine.

## Resources

- 42's *Push_swap* subject, version 1.2, chapters VI and VII.
- NIST Dictionary of Algorithms and Data Structures [selection sort](https://xlinux.nist.gov/dads/HTML/selectionSort.html).
- NIST Dictionary of Algorithms and Data Structures [bucket sort](https://xlinux.nist.gov/dads/HTML/bucketsort.html).
- NIST Dictionary of Algorithms and Data Structures [radix sort](https://xlinux.nist.gov/dads/HTML/radixsort.html).

### AI use

We used Codex and ChatGPT as tutors to reason through argument validation,
stack operations, and the sorting strategies, and to practice explaining the
code in mock evaluations. We consistently instructed both tools to explain
concepts, ask questions, and give hints without providing ready-to-use
implementation code. We also used them to help design and run tests for invalid
inputs, sorting behavior, and benchmark counts. Codex helped draft this README
from the project subject and our task notes.
