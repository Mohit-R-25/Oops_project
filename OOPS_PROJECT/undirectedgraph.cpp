#include <iostream>
#include "undirectedgraph.h"

using namespace std;
// constructor of base class is called:
undirectedgraph::undirectedgraph()
{
}

undirectedgraph::~undirectedgraph()
{
}

// Add an edge in both directions
bool undirectedgraph::add_edge(const string& source, const string& dest, int weight)
{
    int src, dst;
    if(!resolve_edge(source, dest, weight, src, dst))
        return false;
    set_edge(src, dst, weight);
    set_edge(dst, src, weight);
    return true;
}

void undirectedgraph::display() const
{
    int n = get_vertex_count();
    cout << "  ";
    for(int i = 0; i < n; i++)
    {
        cout << get_vertex_label(i) << " ";
    }
    cout << "\n";
    for(int i = 0; i < n; i++)
    {
        cout << get_vertex_label(i) << " ";
        for(int j = 0; j < n; j++)
        {
            cout << get_edge_weight(i, j) << " ";
        }
        cout << "\n";
    }
}
