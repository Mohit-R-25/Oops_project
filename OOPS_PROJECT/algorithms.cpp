#include <iostream>
#include <queue>
#include <climits>
#include <vector>
#include "algorithms.h"

using namespace std;

// ---------------- BFS ----------------

void BFS(const graph& g, const string& start)
{
    int n = g.get_vertex_count();
    int start_index = g.find_vertex(start);
    if(start_index==-1)
    {
        cout << "Starting vertex not found!\n";
        return;
    }
    vector<bool> visited(n, false);
    queue<int> q;
    visited[start_index] = true;
    q.push(start_index);
    cout << "BFS Traversal: ";
    while(!q.empty())
    {
        int current = q.front();
        q.pop();
        cout << g.get_vertex_label(current) << " ";
        for(int i = 0; i < n; i++)
        {
            if(g.get_edge_weight(current, i) !=0 && !visited[i])
            {
                visited[i]=true;
                q.push(i);
            }
        }
    }
    cout << "\n";
}
// ---------------- DFS ----------------

// Recursive helper function
static void DFS_Visit(const graph& g, int current, vector<bool>& visited)
{
    visited[current] = true;

    cout << g.get_vertex_label(current) << " ";

    int n = g.get_vertex_count();

    for(int i = 0; i < n; i++)
    {
        if(g.get_edge_weight(current, i) != 0 && !visited[i])
        {
            DFS_Visit(g, i, visited);
        }
    }
}

// Main DFS function
void DFS(const graph& g, const string& start)
{
    int start_index = g.find_vertex(start);

    if(start_index == -1)
    {
        cout << "Starting vertex not found!\n";
        return;
    }

    vector<bool> visited(g.get_vertex_count(), false);

    cout << "DFS Traversal: ";

    DFS_Visit(g, start_index, visited);

    cout << "\n";
}


// ---------------- DIJKSTRA ----------------

void Dijkstra(const graph& g, const string& start)
{
    int n = g.get_vertex_count();

    int start_index = g.find_vertex(start);

    if(start_index == -1)
    {
        cout << "Starting vertex not found!\n";
        return;
    }

    vector<int> dist(n, INT_MAX);      // all distances start at infinity
    vector<bool> visited(n, false);

    // Distance from source to itself is 0
    dist[start_index] = 0;

    // Repeat for every vertex
    for(int count = 0; count < n - 1; count++)
    {
        int min_distance = INT_MAX;
        int u = -1;

        // Find the unvisited vertex with minimum distance
        for(int i = 0; i < n; i++)
        {
            if(!visited[i] && dist[i] < min_distance)
            {
                min_distance = dist[i];
                u = i;
            }
        }

        // No more reachable vertices
        if(u == -1)
            break;

        visited[u] = true;

        // Update distances of adjacent vertices
        for(int v = 0; v < n; v++)
        {
            int weight = g.get_edge_weight(u, v);

            if(!visited[v] &&
               weight > 0 &&
               weight <= INT_MAX - dist[u] &&     // overflow guard
               dist[u] + weight < dist[v])
            {
                dist[v] = dist[u] + weight;
            }
        }
    }

    // Display shortest distances
    cout << "\nShortest distances from "
         << start << ":\n";

    for(int i = 0; i < n; i++)
    {
        cout << start << " -> "
             << g.get_vertex_label(i) << " : ";

        if(dist[i] == INT_MAX)
            cout << "Unreachable";
        else
            cout << dist[i];

        cout << "\n";
    }
}

// ---------------- PRIM'S ALGORITHM ----------------

void Prim(const undirectedgraph& g, const string& start)
{
    int n = g.get_vertex_count();
    int start_index = g.find_vertex(start);
    if(start_index == -1)
    {
        cout << "Starting vertex not found!\n";
        return;
    }
    vector<int> key(n, INT_MAX);
    vector<int> parent(n, -1);
    vector<bool> visited(n, false);

    // Starting vertex has key 0
    key[start_index] = 0;

    // Repeat until all vertices are considered
    for(int count = 0; count < n; count++)
    {
        int min_key = INT_MAX;
        int u = -1;

        // Find the unvisited vertex with minimum key
        for(int i = 0; i < n; i++)
        {
            if(!visited[i] && key[i] < min_key)
            {
                min_key = key[i];
                u = i;
            }
        }

        // Stop if remaining vertices are disconnected
        if(u == -1)
            break;

        visited[u] = true;

        // Update keys of adjacent vertices
        for(int v = 0; v < n; v++)
        {
            int weight = g.get_edge_weight(u, v);
            if(weight > 0 && !visited[v] && weight < key[v])
            {
                key[v] = weight;
                parent[v] = u;
            }
        }
    }

    // Check whether the graph is connected
    for(int i = 0; i < n; i++)
    {
        if(!visited[i])
        {
            cout << "Minimum Spanning Tree does not exist. Graph is disconnected.\n";
            return;
        }
    }

    // Display Minimum Spanning Tree
    int total_weight = 0;
    cout << "\nMinimum Spanning Tree:\n";
    cout << "Edge\tWeight\n";
    for(int i = 0; i < n; i++)
    {
        if(i != start_index)
        {
            cout << g.get_vertex_label(parent[i])
                 << " - "
                 << g.get_vertex_label(i)
                 << "\t"
                 << key[i] << "\n";
            total_weight += key[i];
        }
    }
    cout << "Total MST Weight: " << total_weight << "\n";
}
