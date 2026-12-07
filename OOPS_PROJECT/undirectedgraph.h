#ifndef UNDIRECTEDGRAPH_H
#define UNDIRECTEDGRAPH_H

#include "graph.h"

class undirectedgraph : public graph
{
public:
    undirectedgraph();
    ~undirectedgraph();
    bool add_edge(const string& source, const string& dest, int weight = 1) override; //add edge in both directions
    void display() const override;
};

#endif
