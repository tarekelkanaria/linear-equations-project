#include "Utils.h"

#include <sstream>   
#include <string>

using namespace std;

string floatToStr(float v)
{
    if (v == (float)(int)v)
    {
        ostringstream ss;
        ss << (int)v;
        return ss.str();
    }

    ostringstream ss;
    ss << v;
    return ss.str();
}

bool isCommandKeyword(const string& s)
{
    return (s == "quit" ||
        s == "num_vars" ||
        s == "equation" ||
        s == "column" ||
        s == "add" ||
        s == "subtract" ||
        s == "substitute" ||
        s == "D" ||
        s == "D_value" ||
        s == "solve");
}

