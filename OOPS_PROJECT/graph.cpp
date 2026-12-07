#include <iostream>
#include <string>
#include <stdexcept>
#include <typeinfo>
#include "graph.h"

using namespace std;


graph::graph()
{
    vertex_count = 0;

    for(int i = 0; i < MAX; i++)
    {
        for(int j = 0; j < MAX; j++)
        {
            adjmatrix[i][j] = 0;
        }
    }
}


graph::~graph()
{
}

bool graph::add_vertex(const string& ver)
{
    if(vertex_count >= MAX)
        return false;

    vertex v(ver);

    for(int i = 0; i < vertex_count; i++)
    {
        if(vertices[i] == v)
            return false;
    }

    vertices[vertex_count] = v;
    vertex_count++;

    return true;
}

// Find the index of a vertex
int graph::find_vertex(const string& ver) const
{
    for(int i = 0; i < vertex_count; i++)
    {
        if(vertices[i].get_label() == ver)
            return i;
    }

    return -1;
}

// Set an edge in the adjacency matrix
void graph::set_edge(int src, int dest, int weight)
{
    if(src < 0 || src >= vertex_count || dest < 0 || dest >= vertex_count)
        throw out_of_range("graph::set_edge: vertex index out of range");
    adjmatrix[src][dest] = weight;
}

// Validate an edge request: positive weight, both vertices must exist
bool graph::resolve_edge(const string& s, const string& d, int w, int& src, int& dst) const
{
    if(w <= 0)               // 0 means "no edge"; negative weights are not supported
        return false;
    src = find_vertex(s);
    dst = find_vertex(d);
    return src != -1 && dst != -1;
}

// Get number of vertices
int graph::get_vertex_count() const
{
    return vertex_count;
}

// Get vertex label using its index
string graph::get_vertex_label(int index) const
{
    if(index < 0 || index >= vertex_count)
        throw out_of_range("graph::get_vertex_label: index out of range");
    return vertices[index].get_label();
}

int graph::get_edge_weight(int src, int dest) const
{
    if(src < 0 || src >= vertex_count || dest < 0 || dest >= vertex_count)
        throw out_of_range("graph::get_edge_weight: vertex index out of range");
    return adjmatrix[src][dest];
}


bool graph::operator==(const graph& other) const
{
    if(typeid(*this) != typeid(other))   // directed != undirected
        return false;

    if(vertex_count != other.vertex_count)
        return false;

    for(int i = 0; i < vertex_count; i++)
    {
        if(!(vertices[i] == other.vertices[i]))
            return false;
    }

    for(int i = 0; i < vertex_count; i++)
    {
        for(int j = 0; j < vertex_count; j++)
        {
            if(adjmatrix[i][j] != other.adjmatrix[i][j])
                return false;
        }
    }

    return true;
}

// Output operator
ostream& operator<<(ostream& os, const graph& gr)
{
    os << "  ";

    for(int i = 0; i < gr.vertex_count; i++)
        os << gr.vertices[i] << " ";

    os << "\n";

    for(int i = 0; i < gr.vertex_count; i++)
    {
        os << gr.vertices[i] << " ";

        for(int j = 0; j < gr.vertex_count; j++)
            os << gr.adjmatrix[i][j] << " ";

        os << "\n";
    }

    return os;
}

// Input operator
istream& operator>>(istream& is, graph& gr)
{
    // Reset the existing graph
    gr.vertex_count = 0;

    for(int i = 0; i < gr.MAX; i++)
    {
        for(int j = 0; j < gr.MAX; j++)
        {
            gr.adjmatrix[i][j] = 0;
        }
    }

    int n, m;

    if(!(is >> n))
        return is;

    if(n < 0 || n > gr.MAX)
    {
        is.setstate(ios::failbit);
        return is;
    }


    for(int i = 0; i < n; i++)
    {
        string label;

        if(!(is >> label))
            return is;

        if(!gr.add_vertex(label))
        {
            is.setstate(ios::failbit);
            return is;
        }
    }

 
    if(!(is >> m))
        return is;

    if(m < 0)
    {
        is.setstate(ios::failbit);
        return is;
    }

    for(int i = 0; i < m; i++)
    {
        string s, d;
        int w;

        if(!(is >> s >> d >> w))
            return is;

        if(!gr.add_edge(s, d, w))
        {
            is.setstate(ios::failbit);
            return is;
        }
    }

    return is;
}
