#include <cassert>
#include <iostream>
#include <sstream>
#include "directedgraph.h"
#include "algorithms.h"
using namespace std;
int main(){
    undirectedgraph g;
    for(string v : {"A","B","C","D"}) g.add_vertex(v);
    assert(!g.add_vertex("A"));
    assert(g.add_edge("A","B",4) && g.add_edge("A","C",1) && g.add_edge("C","B",2));
    assert(!g.add_edge("A","Z",1));
    assert(!g.add_edge("A","D",0));      
    assert(!g.add_edge("C","D",-5));     
    BFS(g,"A"); DFS(g,"A"); Dijkstra(g,"A"); Prim(g,"A");
    g.add_edge("C","D",7); Prim(g,"A");
  
    bool t=false; try{ g.get_vertex_label(7);}catch(const out_of_range&){t=true;} assert(t);
    t=false; try{ g.get_edge_weight(-1,0);}catch(const out_of_range&){t=true;} assert(t);

    int before = vertex::get_count();
    { vertex a("X"); vertex b = a; vertex c; c = b; }
    assert(vertex::get_count() == before);

    undirectedgraph u; directedgraph d;
    u.add_vertex("A"); u.add_vertex("B"); u.add_edge("A","B",3);
    d.add_vertex("A"); d.add_vertex("B"); d.add_edge("A","B",3); d.add_edge("B","A",3);
    assert(!(u == d));
    undirectedgraph u2; u2.add_vertex("A"); u2.add_vertex("B"); u2.add_edge("B","A",3);
    assert(u == u2);

    undirectedgraph in; istringstream is("3 A B C 2 A B 5 B C 7"); is >> in; cout << in;
    undirectedgraph bad; istringstream is2("2 A B 1 A B -4"); is2 >> bad; assert(is2.fail());
    cout << "ALL TESTS PASSED\n";
}
