<div align="center">

# ✨  Sparse Matrix Manager  ✨

**A beautiful, interactive CLI tool to understand how sparse matrices save memory!**
<br>
Built with C for Data Structures Mini Projects

[![C](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![CLI](https://img.shields.io/badge/Interface-CLI-green.svg)](#)
[![Memory Optimization](https://img.shields.io/badge/Focus-Memory_Optimization-orange.svg)](#)

</div>

---

## 🚀 What is this?
**Sparse Matrix Manager** is a visual and interactive command-line application that demonstrates the power of **Sparse Matrices**. If you've ever wondered how compressing zeros in a 2D array actually saves RAM, this tool makes the math crystal clear! 

With colorful ANSI terminal graphics, it walks you through matrix creation, conversion, addition, and even performs real-time memory usage comparisons to tell you if the sparse format is *actually* worth it.

## 🎨 Features
- 🧮 **Interactive Matrix Input**: Type your matrix row by row.
- 🌈 **Beautiful Colored UI**: Highlights non-zero values while dimming out the zeros.
- 🔄 **Sparse Conversion**: Instantly view the `(Row, Col, Value)` triple format representation.
- ➕ **Matrix Addition**: Add two sparse matrices together, right in the compressed format!
- ⚖️ **Memory Comparison Tool**: Generates a visual memory usage bar chart comparing standard 2D arrays against the Sparse Matrix format, giving a clear verdict on whether compression was beneficial.

---

## 🛠️ How to Compile & Run

### Prerequisites
- GCC (or any standard C compiler)
- A terminal that supports ANSI colors (most modern terminals do, including Windows Terminal, VS Code Terminal, macOS Terminal, and Linux Bash).

### Compilation
Open your terminal in the project directory and run:

```bash
gcc sparse_matrix_manager.c -o sparse_matrix_manager
```

### Execution
Run the compiled executable:

**On Windows:**
```bash
.\sparse_matrix_manager.exe
```

**On Linux/Unix/MacOS:**
```bash
./sparse_matrix_manager
```

---

## 📸 Sneak Peek
When you launch the app, you'll be greeted by an interactive menu:

```text
  ┌──────────────────────────────────────────┐
  │          W H A T   T O   D O ?           │
  ├──────────────────────────────────────────┤
  │  [1]  Enter Matrix 1                     │
  │  [2]  Enter Matrix 2                     │
  │  [3]  View  Original Matrix              │
  │  [4]  View  Sparse Representation        │
  │  [5]  Add   Two Matrices                 │
  │  [6]  Compare Memory Usage               │
  │  [0]  Exit                               │
  └──────────────────────────────────────────┘
```

The "**Compare Memory Usage**" feature tells you exactly how many bytes you saved:
> *"✅ VERDICT: Sparse format is RECOMMENDED! Saves 76 bytes — that's 47% less memory!"*

---

## 🧠 How Does It Work?
In a regular `M × N` matrix, memory is allocated for EVERY single grid cell, even if it contains a useless `0`. 
In this **Sparse Matrix** implementation, we only store the *essential* information by keeping track of the `Row`, `Column`, and non-zero `Value`. 

*Rule of thumb: Sparse wins when zeros > 2/3 of the total elements!*

---
<div align="center">
  <sub>Built with ❤️ and C. Keep coding!</sub>
</div>
