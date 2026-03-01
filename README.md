# Linear Equations Solver

A C++ console application that reads a system of linear equations, normalises them to canonical (proper) form, and supports a set of algebraic operations and Cramer's-Rule-based solving.

---

## Table of Contents

- [About the Project](#about-the-project)
- [Features](#features)
- [Requirements](#requirements)
- [Getting Started](#getting-started)
  - [Option A – Visual Studio (Recommended)](#option-a--visual-studio-recommended)
  - [Option B – Command Line with G++](#option-b--command-line-with-g)
- [Input Format](#input-format)
- [Supported Commands](#supported-commands)
- [Sample Session](#sample-session)
- [Authors](#authors)

---

## About the Project

The program reads `n` linear equations from standard input, automatically converts each one to **proper form** (variables alphabetically ordered, duplicate variables merged, constants moved to the right-hand side), then enters an interactive command loop until the user types `quit`.

Solving is performed via **Cramer's Rule**. All coefficient and constant values are treated as `float`.

---

## Features

| Category         | Details                                                                    |
| ---------------- | -------------------------------------------------------------------------- |
| Parsing          | Handles optional coefficients (±1), duplicate variables, and LHS constants |
| Proper form      | Variables sorted alphabetically, duplicates merged, constants on RHS       |
| Level 1 commands | `num_vars`, `equation i`, `column xi`                                      |
| Level 2 commands | `add`, `subtract`, `substitute`                                            |
| Level 3 commands | `D`, `D xi`, `D_value`, `solve`                                            |
| Edge cases       | Singular matrices → `No Solution`                                          |

---

## Requirements

| Requirement          | Details                                                      |
| -------------------- | ------------------------------------------------------------ |
| Language             | C++11 or later                                               |
| IDE (recommended)    | Visual Studio 2019 / 2022 (any edition, including Community) |
| Alternative compiler | GCC 7+ / Clang 6+                                            |
| Operating System     | Windows 10/11, Linux, or macOS                               |
| External libraries   | **None** – standard library only                             |

---

## Getting Started

### Option A – Visual Studio (Recommended)

> This is the primary development environment for this project.

1. **Clone the repository**

   ```
   git clone https://github.com/<your-username>/<your-repo-name>.git
   ```

2. **Open Visual Studio** and select **Create a new project**.

3. Choose **Console App** under C++, then click **Next**.

4. Name the project (e.g. `LinearEquationsSolver`) and click **Create**.

5. **Remove** the auto-generated `<ProjectName>.cpp` file from Solution Explorer.

6. **Add existing items**: right-click **Source Files** → _Add → Existing Item…_ and select all `.cpp` and `.h` files.

7. Press **Ctrl + F5** (Start Without Debugging) to build and run.

---

### Option B – Command Line with G++

1. **Clone the repository**

   ```bash
   git clone https://github.com/<your-username>/<your-repo-name>.git
   cd <your-repo-name>
   ```

2. **Compile** all source files in one command:

   ```bash
   g++ -o solver linear-equations.cpp Utils.cpp Equation.cpp EquationSystem.cpp CramerSolver.cpp -std=c++11
   ```

3. **Run**:
   ```bash
   ./solver
   ```

---

## Input Format

```
n
[equation 1]
[equation 2]
...
[equation n]
[commands]
quit
```

Each equation follows the pattern:

```
[coeff]varName[+/-][coeff]varName...=[constant]
```

**Parsing rules:**

- Coefficient `1` or `-1` may be written without the digit: `x1` means `1x1`, `-x1` means `-1x1`
- Duplicate variables in one equation are merged: `4x1-2x1` → `2x1`
- Constants on the left side are moved right: `2x1+5=10` → `2x1=5`
- Variables are sorted alphabetically in output: `3x2+2x1=5` → `2x1+3x2=5`

---

## Supported Commands

| Command             | Description                                            | Example             |
| ------------------- | ------------------------------------------------------ | ------------------- |
| `num_vars`          | Print count of distinct variables                      | `num_vars`          |
| `equation i`        | Print equation `i` in proper form (1-indexed)          | `equation 2`        |
| `column xi`         | Print coefficient column for variable `xi`             | `column x2`         |
| `add i j`           | Print equation `i` + equation `j`                      | `add 1 3`           |
| `subtract i j`      | Print equation `i` − equation `j`                      | `subtract 2 1`      |
| `substitute xi i j` | Eliminate `xi` from equation `i` using equation `j`    | `substitute x2 1 2` |
| `D`                 | Print the Cramer coefficient matrix                    | `D`                 |
| `D xi`              | Print Cramer matrix with RHS replacing the `xi` column | `D x1`              |
| `D_value`           | Print determinant of the coefficient matrix            | `D_value`           |
| `solve`             | Solve using Cramer's Rule; print each `xi=value`       | `solve`             |
| `quit`              | Exit the program                                       | `quit`              |

---

## Sample Session

**Input**

```
3
2x1+3x2+4x3=16
1x1+2x2+1x3=8
3x1+1x2+2x3=13
num_vars
equation 2
column x1
D
D x2
D_value
solve
quit
```

**Output**

```
3
1x1+2x2+1x3=8
2
1
3
2 3 4
1 2 1
3 1 2
2 16 4
1 8 1
3 13 2
-11
x1=3
x2=2
x3=1
```

---

## Authors

| Name                      | ID    |
| ------------------------- | ----- |
| Tarek Mohammed Abdelraouf | 11202 |
