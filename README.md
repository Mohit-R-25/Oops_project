# Graph Library in C++ (OOP Project)

A small object-oriented graph library written in C++. It models vertices, edges and graphs as classes, supports both **directed** and **undirected** weighted graphs through inheritance, and includes four classic graph algorithms: **BFS**, **DFS**, **Dijkstra's shortest path** and **Prim's minimum spanning tree**.

The graph is stored as an **adjacency matrix** with a fixed capacity of 10 vertices.

## Features

- Abstract `graph` base class with two concrete subclasses: `undirectedgraph` and `directedgraph`
- Weighted edges with validation (weights must be positive)
- Duplicate-vertex detection and unknown-vertex checks
- Bounds-checked access (`std::out_of_range` on invalid indices)
- Stream operators: print a graph with `cout << g`, load one with `cin >> g`
- Graph equality with `==` (a directed graph never equals an undirected one)
- Algorithms: BFS, DFS, Dijkstra, Prim
- Prim's algorithm only accepts `undirectedgraph`, so calling it on a directed graph is a **compile-time error**

## Project Structure

```
.
├── vertex.h / vertex.cpp                  # vertex class (label + static object counter)
├── edge.h / edge.cpp                      # edge class (source, destination, weight)
├── graph.h / graph.cpp                    # abstract base class, adjacency matrix
├── undirectedgraph.h / .cpp               # add_edge sets both directions
├── directedgraph.h / .cpp                 # add_edge sets one direction
├── algorithms.h / algorithms.cpp          # BFS, DFS, Dijkstra, Prim (free functions)
└── main.cpp                               # your driver program
```

### Class overview

| Class | Role |
|---|---|
| `vertex` | A labelled node. Tracks the number of live objects in a static counter and has a correct copy constructor and assignment operator. |
| `edge` | A pair of vertices plus an integer weight. Supports `==`, `<<` and `>>`. |
| `graph` | Abstract base. Owns the vertex array and adjacency matrix. `add_edge` is pure virtual, which makes the class abstract. |
| `undirectedgraph` | Public subclass of `graph`. Each edge is stored in both matrix directions. |
| `directedgraph` | Public subclass of `graph`. Each edge is stored in one direction only. |

### Dependency layout

```
vertex ← edge
vertex ← graph ← undirectedgraph
                ← directedgraph
graph, undirectedgraph ← algorithms
```

There are no circular dependencies.

## Building

Requires a C++11 (or newer) compiler. Using g++:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic *.cpp -o graph_app
./graph_app
```

To catch memory errors while developing, add sanitizers:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -g *.cpp -o graph_app
```


## API Reference

### Graph (`graph`, `undirectedgraph`, `directedgraph`)

| Function | Description |
|---|---|
| `bool add_vertex(const string& label)` | Adds a vertex. Returns `false` if the graph is full (10 vertices) or the label already exists. |
| `bool add_edge(const string& src, const string& dst, int weight = 1)` | Adds an edge. Returns `false` if either vertex is unknown or `weight <= 0`. |
| `int find_vertex(const string& label) const` | Returns the vertex index, or `-1` if not found. |
| `int get_vertex_count() const` | Number of vertices currently in the graph. |
| `string get_vertex_label(int index) const` | Label at an index. Throws `std::out_of_range` for an invalid index. |
| `int get_edge_weight(int src, int dst) const` | Matrix entry (`0` means no edge). Throws `std::out_of_range` for invalid indices. |
| `void display() const` | Prints the adjacency matrix. |
| `bool operator==(const graph&) const` | Equal only if same graph type, same vertices in the same order, and same matrix. |

### Algorithms

| Function | Works on | Output |
|---|---|---|
| `BFS(const graph&, const string& start)` | directed and undirected | Visit order, level by level |
| `DFS(const graph&, const string& start)` | directed and undirected | Visit order, depth first |
| `Dijkstra(const graph&, const string& start)` | directed and undirected | Shortest distance to every vertex, or `Unreachable` |
| `Prim(const undirectedgraph&, const string& start)` | **undirected only** | MST edges and total weight, or a message if the graph is disconnected |

All algorithms print "Starting vertex not found!" if the start label does not exist.

| Algorithm | Time complexity (V vertices, adjacency matrix) |
|---|---|
| BFS | O(V²) |
| DFS | O(V²) |
| Dijkstra | O(V²) |
| Prim | O(V²) |

### Reading a graph from a stream

`operator>>` expects this format:

```
<n> <label_1> ... <label_n> <m> <src_1> <dst_1> <weight_1> ... <src_m> <dst_m> <weight_m>
```

Example:

```cpp
undirectedgraph g;
istringstream in("3 A B C 2 A B 5 B C 7");
in >> g;
```

If anything is invalid (too many vertices, duplicate label, unknown vertex, non-positive weight, truncated input), the stream's failbit is set. The graph may be left partially filled.

## Design Rules and Limitations

- **Edge weights must be positive integers.** A matrix entry of `0` means "no edge", so zero-weight and negative-weight edges are rejected by `add_edge`.
- **Capacity is 10 vertices** (`graph::MAX`).
- **Vertex labels cannot contain whitespace** if you want to load them with `operator>>`.
- Self-loops are accepted by `add_edge`; they do not affect any of the algorithms.
- Algorithms print their results directly to `cout` rather than returning them.
- The `edge` class is a standalone value type; the graph itself stores weights in the matrix and does not use `edge` objects internally.

## Testing

A good set of checks to run on any change:

| Scenario | Expected |
|---|---|
| Add duplicate vertex | `add_vertex` returns `false` |
| Add 11th vertex | `add_vertex` returns `false` |
| Edge to unknown vertex | `add_edge` returns `false` |
| Edge with weight `0` or negative | `add_edge` returns `false` |
| `get_vertex_label(7)` on a 1-vertex graph | throws `std::out_of_range` |
| Copy a `vertex` object | `vertex::get_count()` unchanged after both are destroyed |
| Undirected graph vs directed graph with the same symmetric matrix | `==` returns `false` |
| Prim on a graph with an isolated vertex | "Graph is disconnected" message |
| Dijkstra on a vertex with no outgoing edges | every other vertex is `Unreachable` |
| `Prim(directed_graph, ...)` | does not compile |

## OOP Concepts Demonstrated

- **Encapsulation:** matrix, vertices and counters are private; `set_edge` and `resolve_edge` are protected helpers for subclasses.
- **Abstraction:** `graph` is an abstract class with a pure virtual `add_edge`.
- **Inheritance:** `undirectedgraph` and `directedgraph` publicly inherit from `graph`.
- **Polymorphism:** `operator>>` is defined once on the base class and calls the correct `add_edge` for the actual graph type through a virtual call; destruction through a base pointer is safe because `graph` has a virtual destructor.
- **Operator overloading:** `==`, `<<` and `>>` on `vertex`, `edge` and `graph`.
- **Static members:** `vertex::count` with a static `get_count()`.
- **Rule of Three:** `vertex` defines its destructor, copy constructor and copy assignment so the static counter stays correct.
- **Composition:** `graph` has an array of `vertex` objects; `edge` has two `vertex` members.
- **Exception handling:** bounds violations throw `std::out_of_range`.
- **const correctness:** all read-only member functions are `const`, and algorithms take `const graph&`.
