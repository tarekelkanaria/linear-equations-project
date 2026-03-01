#ifndef UTILS_H
#define UTILS_H

#include <string>

using namespace std;


/*
   HELPER: floatToStr
   Converts a float to a clean string:
     3.0  →  "3"      (no unnecessary decimal)
     1.5  →  "1.5"
*/
string floatToStr(float v);


/*
   HELPER: isCommandKeyword(s)

   Returns true if s is a known command keyword.
   Used to disambiguate "D" (alone) vs "D varName".
*/
bool isCommandKeyword(const string& s);


#endif // UTILS_H
