#ifndef CRAMERSOLVER_H
#define CRAMERSOLVER_H
/*
   CLASS  CramerSolver

   Handles all matrix / determinant / Cramer operations.
   Holds a const reference to the EquationSystem it works on.
*/

#include "EquationSystem.h"

class CramerSolver
{
public:
    const EquationSystem& sys;

    /* Constructor */
    explicit CramerSolver(const EquationSystem& s);

    /*
       determinant(mat)  →  float

       Computes det(mat) recursively via cofactor (Laplace)
       expansion along the first row.

       Base cases:
         1×1 → mat[0][0]
         2×2 → ad − bc

       Recursive step (n×n):
         det = Σ_col  (-1)^col * mat[0][col] * det(minor_col)
       where minor_col is mat with row 0 and column col removed.
     */
    float determinant(const vector<vector<float>>& mat) const;


    /*
         printD()
         Prints the n×n coefficient matrix (Cramer's D matrix).
         Space-separated values; one row per line.
    */
    void printD() const;

    /*
      printDVar(varName)
      Cramer's matrix for varName: coefficient matrix with
      the varName column replaced by the RHS vector b.
    */
    void printDVar(const string& varName) const;

    /* Returns det(A), the determinant of the coefficient matrix */
    float getDValue() const;

    /*
      solve()

       Cramer's Rule:  xi = det(Ai) / det(A)
       where Ai = A with column i replaced by b.

       Prints "No Solution" if det(A) ≈ 0.
       Otherwise prints "xi=value" for every variable.
   */
    void solve() const;
};
#endif // CRAMERSOLVER_H