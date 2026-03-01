#ifndef EQUATION_H
#define EQUATION_H
/*
   CLASS  Equation

   WHAT IT STORES
   terms : map<string, float>
       Each entry is  variableName → coefficient.
       std::map keeps keys in alphabetical (lexicographic) order
       automatically, so "proper form rule 1" (variables ordered
       left-to-right alphabetically) is free.
 */

#include <string>
#include <map>
#include <vector>
#include "Utils.h"


using namespace std;


class Equation
{
public:
    map<string, float> terms;
    float rhs;

    Equation();

    void parse(const string& raw);

    string toString() const;

    float getCoeff(const string& varName) const;

    void removeZeroTerms();
};

#endif // EQUATION_H