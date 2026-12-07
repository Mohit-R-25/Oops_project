#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <string>
#include "graph.h"
#include "undirectedgraph.h"

using namespace std;

void BFS(const graph& g, const string& start);
void DFS(const graph& g, const string& start);
void Dijkstra(const graph& g, const string& start);
void Prim(const undirectedgraph& g, const string& start); // MST is only defined for undirected graphs

#endif
