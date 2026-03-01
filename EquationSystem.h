#ifndef EQUATIONSYSTEM_H
#define EQUATIONSYSTEM_H

/*
   CLASS  EquationSystem

   Owns all Equation objects and the master sorted variable list.
   Provides: readInput, numVars, getEquation, printColumn,
             addEquations, subtractEquations, substituteVar,
             buildMatrix.
*/

#include <vector>
#include <set>

#include "Equation.h"

class EquationSystem
{
public:
    vector<Equation> equations;   // equations[0] = equation 1
    vector<string>   vars;        // sorted unique variable names

    /*
      readInput()
      Reads n from stdin, then n equation strings.
    */
    void readInput();

    /*
      collectVars()
      Gathers all variable names used across every equation,
      de-duplicates with a set, stores sorted in `vars`.
   */
    void collectVars();

    /* Returns the count of distinct variables */
    int numVars() const;

    /* Returns equation i (1-indexed) */
    const Equation& getEquation(int i) const;

    /*
      printColumn(varName)
      Prints the coefficient of varName for every equation,
      one per line.  Prints 0 when the variable is absent.
   */
    void printColumn(const string& varName) const;

    /*
      addEquations(i, j)  (1-indexed)
      Returns equation_i + equation_j.
      Coefficients of the same variable are summed; RHS summed.
    */
    Equation addEquations(int i, int j) const;

    /*
      subtractEquations(i, j)  (1-indexed)
      Returns equation_i − equation_j.
   */
    Equation subtractEquations(int i, int j) const;

    /*
       substituteVar(varName, eqIdx, srcIdx)

       Eliminates `varName` from equation `eqIdx` by using
       equation `srcIdx` (scale-and-subtract method).

       HOW IT WORKS:
         c1 = coefficient of varName in eqIdx
         c2 = coefficient of varName in srcIdx
         scale = c1 / c2

         Multiply each term of srcIdx by `scale`, then subtract
         from eqIdx.  The varName terms cancel exactly.

       Example (substitute x2 using eq2 into eq1):
         eq1: 2x1 + 3x2 + 4x3 = 16   c1 = 3
         eq2: 1x1 + 2x2 + 1x3 = 8    c2 = 2   scale = 1.5
         scaled eq2: 1.5x1 + 3x2 + 1.5x3 = 12
         result: 0.5x1 + 2.5x3 = 4
    */
    Equation substituteVar(const string& varName,
        int eqIdx, int srcIdx) const;

    /*
       buildMatrix(A, b)
       Fills n×m matrix A and vector b.
         A[i][j] = coefficient of vars[j] in equation i
         b[i]    = RHS of equation i
       Column order follows `vars` (alphabetical).
    */
    void buildMatrix(vector<vector<float>>& A,
        vector<float>& b) const;
};

#endif // EQUATIONSYSTEM_H