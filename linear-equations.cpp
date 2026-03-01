/*
 DESIGN OVERVIEW
 Three classes collaborate:

   Equation        – represents ONE equation.
                     Parses a raw string, stores a sorted map of
                     variable→coefficient plus a float RHS.
                     Converts back to proper-form string.

   EquationSystem  – owns all Equation objects + variable list.
                     Implements add, subtract, substitute and
                     builds the coefficient matrix.

   CramerSolver    – uses the matrix to compute determinants
                     and solve via Cramer's Rule.

 main() reads input then loops over commands until "quit".
*/

#include <iostream>
#include <string>

#include "Utils.h"
#include "EquationSystem.h"
#include "CramerSolver.h"

using namespace std;

/*
   HELPER: executeCommand
   Executes one command.  Returns false on "quit".

   The "D" command is the only one that needs to peek at the
   next token (to tell "D" from "D x2").  We handle this by
   reading one more token and checking isCommandKeyword():
     • Keyword   → print D alone, recurse on that keyword.
     • Non-keyword → treat it as a variable name (D xi).
 */
bool executeCommand(const string& cmd,
    EquationSystem& sys,
    CramerSolver& solver)
{
    if (cmd == "quit")
    {
        return false;
    }
    else if (cmd == "num_vars")
    {
        cout << sys.numVars() << "\n";
    }
    else if (cmd == "equation")
    {
        int i; cin >> i;
        cout << sys.getEquation(i).toString() << "\n";
    }
    else if (cmd == "column")
    {
        string varName; cin >> varName;
        sys.printColumn(varName);
    }
    else if (cmd == "add")
    {
        int i, j; cin >> i >> j;
        cout << sys.addEquations(i, j).toString() << "\n";
    }
    else if (cmd == "subtract")
    {
        int i, j; cin >> i >> j;
        cout << sys.subtractEquations(i, j).toString() << "\n";
    }
    else if (cmd == "substitute")
    {
        string varName; int i, j;
        cin >> varName >> i >> j;
        cout << sys.substituteVar(varName, i, j).toString() << "\n";
    }
    else if (cmd == "D")
    {
        /*
         * Peek at the next token.
         *   No more input    → print D alone.
         *   Next is a keyword → print D alone, then execute that keyword.
         *   Next is a varname → print D xi.
         */
        string next;
        if (!(cin >> next))
        {
            solver.printD();                             // D alone at EOF
        }
        else if (isCommandKeyword(next))
        {
            solver.printD();                             // D alone
            executeCommand(next, sys, solver);           // handle peeked cmd
        }
        else
        {
            solver.printDVar(next);                      // D varName
        }
    }
    else if (cmd == "D_value")
    {
        cout << floatToStr(solver.getDValue()) << "\n";
    }
    else if (cmd == "solve")
    {
        solver.solve();
    }

    return true;
}

int main()
{
    // 1. Read and parse all equations
    EquationSystem system;
    system.readInput();

    // 2. Create solver
    CramerSolver solver(system);

    // 3. Command loop
    string cmd;
    while (cin >> cmd)
    {
        bool keepGoing = executeCommand(cmd, system, solver);
        if (!keepGoing) break;
    }

    return 0;
}
