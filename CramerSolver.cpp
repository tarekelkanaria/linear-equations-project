#include <iostream>
#include "CramerSolver.h"

CramerSolver::CramerSolver(const EquationSystem& s) : sys(s) {}

float CramerSolver::determinant(const vector<vector<float>>& mat) const
{
    int n = (int)mat.size();

    if (n == 1) return mat[0][0];

    if (n == 2)
        return mat[0][0] * mat[1][1] - mat[0][1] * mat[1][0];

    float det = 0.0f;
    for (int col = 0; col < n; ++col)
    {
        // Build (n-1)×(n-1) minor: skip row 0 and `col`
        vector<vector<float>> sub(n - 1, vector<float>(n - 1));
        for (int r = 1; r < n; ++r)
        {
            int sc = 0;
            for (int c = 0; c < n; ++c)
            {
                if (c == col) continue;
                sub[r - 1][sc++] = mat[r][c];
            }
        }
        float sign = (col % 2 == 0) ? 1.0f : -1.0f;
        det += sign * mat[0][col] * determinant(sub);
    }
    return det;
}

void CramerSolver::printD() const
{
    vector<vector<float>> A;
    vector<float> b;
    sys.buildMatrix(A, b);

    for (const auto& row : A)
    {
        for (int j = 0; j < (int)row.size(); ++j)
        {
            if (j > 0) cout << " ";
            cout << floatToStr(row[j]);
        }
        cout << "\n";
    }
}

void CramerSolver::printDVar(const string& varName) const
{
    vector<vector<float>> A;
    vector<float> b;
    sys.buildMatrix(A, b);

    // Find column index of varName
    int colIdx = -1;
    for (int j = 0; j < (int)sys.vars.size(); ++j)
        if (sys.vars[j] == varName) { colIdx = j; break; }

    for (int i = 0; i < (int)A.size(); ++i)
    {
        for (int j = 0; j < (int)A[i].size(); ++j)
        {
            if (j > 0) cout << " ";
            cout << floatToStr(j == colIdx ? b[i] : A[i][j]);
        }
        cout << "\n";
    }
}

float CramerSolver::getDValue() const
{
    vector<vector<float>> A;
    vector<float> b;
    sys.buildMatrix(A, b);
    return determinant(A);
}

void CramerSolver::solve() const
{
    vector<vector<float>> A;
    vector<float> b;
    sys.buildMatrix(A, b);

    float detA = determinant(A);

    if (fabsf(detA) < 1e-9f)
    {
        cout << "No Solution\n";
        return;
    }

    int m = (int)sys.vars.size();
    for (int vi = 0; vi < m; ++vi)
    {
        vector<vector<float>> Ai = A;
        for (int row = 0; row < (int)A.size(); ++row)
            Ai[row][vi] = b[row];

        cout << sys.vars[vi] << "=" << floatToStr(determinant(Ai) / detA) << "\n";
    }
}
