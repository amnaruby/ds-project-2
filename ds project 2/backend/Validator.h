#pragma once
#include "AlgorithmState.h"
namespace Validator
{
bool traversal(const Graph &, int, const Result &, bool breadth);
bool shortest(const Graph &, int, const Result &, bool unweighted = false);
bool tree(const Graph &, const Result &);
bool schedule(const Graph &, const Result &);
bool coloring(const Graph &, const Result &);
bool critical(const Graph &, const Result &);
bool flow(const Graph &, int, int, const Result &);
bool districts(const Graph &, const Result &);
} // namespace Validator
namespace Validator
{
bool mapAnswer(const Graph &, int, const IDs &);
bool routeCost(const Graph &, const IDs &, long long);
} // namespace Validator
