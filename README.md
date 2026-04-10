<div align="center">

# Sparse Matrix Manager

**A CLI tool to understand how sparse matrices save memory.**
<br>
Built with C &nbsp;·&nbsp; Data Structures Mini Project

[![C](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![CLI](https://img.shields.io/badge/Interface-CLI-green.svg)](#)
[![Memory Optimization](https://img.shields.io/badge/Focus-Memory_Optimization-orange.svg)](#)

</div>

---

## What is this?

Sparse Matrix Manager is a command-line application that demonstrates how sparse matrices work. Most real-world matrices are filled with zeros - this tool stores only the non-zero values as `(row, col, value)` triplets, and shows you exactly how much memory that saves compared to a regular 2D array.

## Features

- **Matrix Input** - Enter Matrix A and Matrix B row by row, up to 10×10
- **Sparse Conversion** - Automatically extracts and stores only the non-zero elements
- **Display Original** - View Matrix A as a full grid
- **Sparse View** - See the triplet table of stored non-zero elements
- **Matrix Addition** - Add A and B directly in sparse form (same dimensions required)
- **Memory Comparison** - Breaks down bytes used by dense vs sparse storage and tells you which one wins

---

## How to Compile & Run

**Prerequisites:** GCC or any standard C compiler

**Compile:**
```bash
gcc sparse_matrix.c -o sparse_matrix
```

**Run:**
```bash
# Linux / macOS
./sparse_matrix

# Windows
.\sparse_matrix.exe
```

---

## Menu

```
-------------------------------------------------------
  MENU
-------------------------------------------------------
  1. Input Matrix A
  2. Input Matrix B
  3. Display Matrix A (original)
  4. Display Sparse Representation of A
  5. Add Matrix A + B
  6. Memory Comparison for Matrix A
  7. Exit
-------------------------------------------------------
```

---

## How it works

A normal `M × N` matrix allocates memory for every cell, including zeros. This implementation stores only the non-zero elements as triplets:

```
0  0  3        Row  Col  Value
0  4  0   →     0    2      3
0  0  5          1    1      4
                 2    2      5
```

The memory comparison feature calculates:
- **Dense storage:** `rows × cols × sizeof(int)`
- **Sparse storage:** `(non-zero count × sizeof(Element)) + overhead`

It then tells you whether sparse was worth it for your matrix.

> Rule of thumb: sparse wins when more than two-thirds of the elements are zero.

---

<div align="center">
  <sub>Built in C.</sub>
</div>