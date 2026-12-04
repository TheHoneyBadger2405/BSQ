# BSQ

BSQ (Biggest Square) is a C program that finds the largest square of empty cells in a map and prints the map with that square marked. It can process one or more map files in a single run.

## Build

Requirements: a C compiler, `make`, and (optionally) Perl to generate random maps.

Build the program with:

```sh
make
```

This creates the `bsq` executable. The Makefile also provides the usual cleanup targets:

```sh
make clean   # remove object files
make fclean  # remove object files and the executable
make re      # rebuild from scratch
```

## Run

Pass one or more map files as arguments:

```sh
./bsq map.txt
./bsq map1.txt map2.txt
```

Each map is processed in order. The program prints `map error` for a file it cannot read or process, then continues with the remaining files.

## Map format

A map starts with a header followed by its rows:

```text
<row_count><empty_char><obstacle_char><full_char>
<map row 1>
<map row 2>
...
```

For example:

```text
5.ox
.....
..o..
.....
.o...
.....
```

In this example, the map has five rows, `.` represents an empty cell, `o` an obstacle, and `x` marks the largest empty square in the output. The three symbols must be distinct. Rows must have the same width, and the map should end each row with a newline.

## How it works

The program converts empty cells and obstacles into a numeric grid. For each empty cell, it calculates the largest square ending at that cell from the minimum of the values above, to the left, and diagonally above-left. It then finds the largest value and uses its position to mark the square in the printed map.

## Generate a map

`map.pl` writes a random map to standard output. It accepts a width, a height, and a density threshold:

```sh
perl map.pl 50 30 5 > generated_map.txt
./bsq generated_map.txt
```

## Source files

- `main.c` handles command-line arguments and coordinates map processing.
- `file.c` reads map files and calculates their dimensions.
- `check_valid.c` checks the map header, symbols, and row widths.
- `map.c` builds the grid and prints the solved map.
- `solve.c` calculates the largest square.
- `map.pl` generates random maps for manual use.