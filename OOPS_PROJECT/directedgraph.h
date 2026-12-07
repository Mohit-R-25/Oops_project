#ifndef DIRECTEDGRAPH_H
#define DIRECTEDGRAPH_H

#include "graph.h"

class directedgraph : public graph
{
public:
    directedgraph();
    ~directedgraph();
    bool add_edge(const string& source, const string& dest, int weight = 1) override; //add edge in only one direction
    void display() const override;
};

#endif
