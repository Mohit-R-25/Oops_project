#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>
#include <string>
#include "vertex.h"

using namespace std;

//abstract base class:
class graph{

    private:
        static const int MAX = 10; //maximum number of vertices allowed, must be constant and static because it is an instance of class, not each individual graph object
        
        vertex vertices[MAX];
        int adjmatrix[MAX][MAX] = {};
        int vertex_count = 0;


    protected:
	    
	    void set_edge(int src, int dest, int weight);

	    // Validates an edge request and converts labels to indices.
	    // Returns false if weight <= 0 or either vertex does not exist.
	    bool resolve_edge(const string& s, const string& d, int w, int& src, int& dst) const;

	    
    public:
        graph(); //constructor
	int get_vertex_count() const;
	string get_vertex_label(int index) const;
	int get_edge_weight(int src, int dest) const;

        bool add_vertex(const string& ver); // return true if the vertex was successfully added (to make sure it does not go higher than MAX)
        virtual bool add_edge(const string& source, const string& dest, int weight = 1) = 0;
	int find_vertex(const string& ver) const;
        virtual void display() const = 0; //print the graph as a 2d array in which each row and coloumn represents a vertex(the matrix will be symmetric because its undirected)
        /* example output:
                A   B   C
            A   0   5   3
            B   5   0   2
            C   3   2   0
        */
	virtual ~graph();
       	//removed graph addition function, since graph class is now abstract
        bool operator==(const graph& other) const; //for checking equality of each vertex and edge's weights to determine equality of 2 graphs

        friend ostream& operator<<(ostream& os, const graph& gr);
        friend istream& operator>>(istream& is, graph& gr);
};
#endif
