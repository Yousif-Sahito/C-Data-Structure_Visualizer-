# C Data Structure Visualizer

A menu-driven C console program that demonstrates common data structures and an array-sorting algorithm through printed, animated state changes.

## Demonstrations

- Bubble sort with highlighted array elements and progress output
- Stack operations
- Singly linked-list operations
- Linear queue operations
- Binary search tree insertion and traversal/visualization

The program uses terminal output, ANSI color codes, and short delays to make operations easier to follow. It is an educational console visualizer, not a graphical application.

## Build and run

Install a C compiler such as GCC, then compile from the repository root:

```sh
gcc DSA_Project.c -o dsa-visualizer
./dsa-visualizer
```

On Windows with MinGW, run `dsa-visualizer.exe` after compilation. The program uses the platform console to clear the screen; use a terminal that supports ANSI colors for the intended display.
