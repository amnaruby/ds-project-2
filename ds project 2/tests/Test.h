#pragma once
#include "../backend/GraphAlgorithms.h"
#include "../backend/ReferenceGraphs.h"
#include "../backend/Validator.h"
#include <algorithm>
#include <fstream>
#include <iostream>
using namespace GraphAlgorithms;
void check(bool ok, const char *input, const char *expected);
void graphTests();
void validatorTests();
void benchmark();
template <class T> void print(std::ostream &out, const char *name, const T &values)
{
    if (values.empty())
        return;
    out << " " << name << "=[";
    for (auto x : values)
        if (x == INF)
            out << "INF ";
        else
            out << x << " ";
    out << "]";
}
