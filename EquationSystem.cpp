#include <iostream>
#include "EquationSystem.h"

void EquationSystem::readInput()
{
    int n;
    cin >> n;
    cin.ignore();   // skip newline after the integer

    equations.resize(n);
    for (int i = 0; i < n; ++i)
    {
        string line;
        getline(cin, line);
        if (!line.empty() && line.back() == '\r')
            line.pop_back();         // strip Windows line ending
        equations[i].parse(line);
    }

    collectVars();
}

void EquationSystem::collectVars()
{
    set<string> varSet;
    for (const auto& eq : equations)
        for (const auto& kv : eq.terms)
            varSet.insert(kv.first);

    vars.assign(varSet.begin(), varSet.end());
}

int EquationSystem::numVars() const { return (int)vars.size(); }

const Equation& EquationSystem::getEquation(int i) const
{
    return equations[i - 1];
}

void EquationSystem::printColumn(const string& varName) const
{
    for (const auto& eq : equations)
        cout << floatToStr(eq.getCoeff(varName)) << "\n";
}

Equation EquationSystem::addEquations(int i, int j) const
{
    const Equation& A = equations[i - 1];
    const Equation& B = equations[j - 1];

    Equation result = A;          // start with a copy of A
    result.rhs += B.rhs;

    for (const auto& kv : B.terms)
        result.terms[kv.first] += kv.second;

    result.removeZeroTerms();
    return result;
}

Equation EquationSystem::subtractEquations(int i, int j) const
{
    const Equation& A = equations[i - 1];
    const Equation& B = equations[j - 1];

    Equation result = A;
    result.rhs -= B.rhs;

    for (const auto& kv : B.terms)
        result.terms[kv.first] -= kv.second;

    result.removeZeroTerms();
    return result;
}

Equation EquationSystem::substituteVar(const string& varName,
    int eqIdx, int srcIdx) const
{
    const Equation& eq1 = equations[eqIdx - 1];
    const Equation& eq2 = equations[srcIdx - 1];

    float c1 = eq1.getCoeff(varName);
    float c2 = eq2.getCoeff(varName);

    if (c1 == 0.0f || c2 == 0.0f) return eq1;  // nothing to do

    float scale = c1 / c2;

    // Build scaled copy of eq2
    Equation scaled;
    scaled.rhs = eq2.rhs * scale;
    for (const auto& kv : eq2.terms)
        scaled.terms[kv.first] = kv.second * scale;

    // Subtract scaled eq2 from eq1
    Equation result = eq1;
    result.rhs -= scaled.rhs;
    for (const auto& kv : scaled.terms)
        result.terms[kv.first] -= kv.second;

    result.removeZeroTerms();
    return result;
}

void EquationSystem::buildMatrix(vector<vector<float>>& A,
    vector<float>& b) const
{
    int n = (int)equations.size();
    int m = (int)vars.size();

    A.assign(n, vector<float>(m, 0.0f));
    b.resize(n);

    for (int i = 0; i < n; ++i)
    {
        b[i] = equations[i].rhs;
        for (int j = 0; j < m; ++j)
            A[i][j] = equations[i].getCoeff(vars[j]);
    }
}