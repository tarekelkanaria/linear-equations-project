#include "Equation.h"

Equation::Equation() : rhs(0.0f) {}

/*
parse(raw)
       Converts a raw string like "2x1+3x2+4x3=16" into the
       internal map.

       STEP-BY-STEP:
       1. Split at '=' → lhsStr and rhsStr.
       2. Parse rhs as a float.
       3. Prepend '+' to lhsStr so every term starts with a sign.
       4. Walk the string; every time we hit '+' or '-' we have
          found the boundary of a new term.  Collect each term
          as a substring.
       5. For each term:
             a. Read the sign (+/-) from the first character.
             b. Find the first letter — that is where the variable
                name starts.
             c. If no letter exists it is a plain constant;
                subtract it from rhs (moving it to the right side).
             d. Otherwise split into [digits] + [varName].
                If no digits before the letter, coefficient = 1.
       6. Merge duplicate variable entries via +=.
       7. Remove any terms whose coefficient became 0.
*/

void Equation::parse(const string& raw)
{
    // ── 1 & 2: split at '=' 
    size_t eqPos = raw.find('=');
    string lhsStr = raw.substr(0, eqPos);
    string rhsStr = raw.substr(eqPos + 1);
    rhs = (float)atof(rhsStr.c_str());

    // ── 3: ensure every term begins with a sign 
    string lhs = lhsStr;
    if (!lhs.empty() && lhs[0] != '+' && lhs[0] != '-')
        lhs = "+" + lhs;

    // ── 4: split into tokens at '+' or '-' 
    vector<string> tokens;
    size_t start = 0;
    for (size_t i = 1; i < lhs.size(); ++i)
    {
        if (lhs[i] == '+' || lhs[i] == '-')
        {
            tokens.push_back(lhs.substr(start, i - start));
            start = i;
        }
    }
    tokens.push_back(lhs.substr(start));   // last token

    // ── 5, 6, 7: process each token
    for (const string& tok : tokens)
    {
        if (tok.empty()) continue;

        // 5a. Read sign
        float  sign = 1.0f;
        size_t idx = 0;
        if (tok[0] == '+') { sign = 1.0f; idx = 1; }
        else if (tok[0] == '-') { sign = -1.0f; idx = 1; }

        // 5b. Find first letter (start of variable name)
        size_t varStart = string::npos;
        for (size_t i = idx; i < tok.size(); ++i)
        {
            char c = tok[i];
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
            {
                varStart = i; break;
            }
        }

        // 5c. Pure constant on LHS → move to RHS
        if (varStart == string::npos)
        {
            float val = (float)atof(tok.substr(idx).c_str());
            rhs -= sign * val;
        }
        // 5d. Variable term
        else
        {
            string varName = tok.substr(varStart);

            float coeff;
            if (varStart == idx)
                coeff = sign * 1.0f;    // implicit coefficient 1
            else
                coeff = sign * (float)atof(
                    tok.substr(idx, varStart - idx).c_str());

            terms[varName] += coeff;    // 6. merge duplicates
        }
    }

    removeZeroTerms();   // 7. clean up
}

/*
      toString()

      Produces the proper-form string, e.g. "2x1+3x2-1x3=4".

      Iterates the map → variables come out alphabetically.
      First term: no leading '+'; negative terms lead with '-'.
      Later terms: explicit '+' or '-' before the coefficient.
*/

string Equation::toString() const
{
    string result;
    bool first = true;

    for (const auto& kv : terms)    // alphabetical due to map
    {
        float  c = kv.second;
        string name = kv.first;

        if (first)
        {
            if (c < 0) result += "-";
            result += floatToStr(fabsf(c)) + name;
            first = false;
        }
        else
        {
            result += (c < 0 ? "-" : "+");
            result += floatToStr(fabsf(c)) + name;
        }
    }

    if (first) result = "0";   // all terms cancelled

    result += "=" + floatToStr(rhs);
    return result;
}

/*
    getCoeff(varName)
    Returns the coefficient of varName, or 0 if absent.
*/

float Equation::getCoeff(const string& varName) const
{
    auto it = terms.find(varName);
    return (it != terms.end()) ? it->second : 0.0f;
}

/*
   removeZeroTerms()
   Erases any term whose coefficient is exactly 0.
*/

void Equation::removeZeroTerms()
{
    for (auto it = terms.begin(); it != terms.end(); )
    {
        if (it->second == 0.0f) it = terms.erase(it);
        else                    ++it;
    }
}
