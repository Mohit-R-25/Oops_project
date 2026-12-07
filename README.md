# Graph Theory Explorer (C++ OOP Project)

An interactive, menu-driven C++ program built on a small object-oriented graph library. You can create **directed** or **undirected** weighted graphs, add vertices and edges, display the adjacency matrix, and run **BFS**, **DFS**, **Dijkstra's shortest path** and **Prim's minimum spanning tree**.

The program holds **up to two graphs at once**, so you can **compare** them with `==` or **add** them with `+`.

## Features

- Menu-driven console interface (`main.cpp`)
- Abstract `graph` base class with `undirectedgraph` and `directedgraph` subclasses
- Two graph slots with a switchable active graph
- Graph comparison with `==`
- Graph addition with `+` (union of vertices, summed edge weights)
- Algorithms: BFS, DFS, Dijkstra, Prim
- Input validation: duplicate vertices, unknown vertices, non-positive weights, vertex capacity
- Bounds-checked access (`std::out_of_range` on invalid indices)
- Prim's algorithm is restricted to undirected graphs

## Project Structure

```
.
├── main.cpp                               # interactive menu, two-graph logic, operator+
├── vertex.h / vertex.cpp                  # vertex class (label + static object counter)
├── edge.h / edge.cpp                      # edge class (source, destination, weight)
├── graph.h / graph.cpp                    # abstract base class, adjacency matrix
├── undirectedgraph.h / .cpp               # add_edge sets both directions
├── directedgraph.h / .cpp                 # add_edge sets one direction
└── algorithms.h / algorithms.cpp          # BFS, DFS, Dijkstra, Prim (free functions)
```

| Class / file | Role |
|---|---|
| `vertex` | A labelled node with a static live-object counter and a correct copy constructor and assignment operator. |
| `edge` | A pair of vertices plus a weight. Supports `==`, `<<` and `>>`. |
| `graph` | Abstract base. Owns the vertices and adjacency matrix. `add_edge` is pure virtual. |
| `undirectedgraph` | Each edge is stored in both matrix directions. |
| `directedgraph` | Each edge is stored in one direction only. |
| `algorithms` | Free functions that work on any `graph` (Prim requires an `undirectedgraph`). |
| `main.cpp` | Menus, the two graph slots, and the free `operator+` for graph addition. |

## Building and Running

Requires a C++11 (or newer) compiler. With g++:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic *.cpp -o graph_app
./graph_app
```

To catch memory errors while developing:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -g *.cpp -o graph_app
```

## Using the Program

### Main menu

```
========== GRAPH THEORY EXPLORER ==========
Active: Graph 1 (empty)
1. Create Graph
2. Vertex Operations
3. Edge Operations
4. Display Graph
5. Graph Algorithms
6. Switch Active Graph
7. Compare Graphs (==)
8. Add Graphs (+)
9. Exit
Choice :
```

The `Active:` line always shows which graph slot you are editing and what it contains, for example `Active: Graph 2 (Undirected, 3 vertices)`.

| Option | What it does |
|---|---|
| 1. Create Graph | Creates an undirected or directed graph in the **active** slot. An existing graph in that slot is replaced. |
| 2. Vertex Operations | Add a vertex to the active graph. |
| 3. Edge Operations | Add an edge (source, destination, weight) to the active graph. |
| 4. Display Graph | Prints the active graph's adjacency matrix. |
| 5. Graph Algorithms | BFS, DFS, Dijkstra or Prim on the active graph, from a start vertex you enter. |
| 6. Switch Active Graph | Choose Graph 1 or Graph 2 as the active graph. |
| 7. Compare Graphs (`==`) | Tells you whether Graph 1 and Graph 2 are equal. |
| 8. Add Graphs (`+`) | Adds Graph 1 and Graph 2 and lets you store or discard the result. |
| 9. Exit | Frees both graphs and quits. |

You only need the second graph if you want to compare or add. If you never create it, the program works with a single graph exactly as before.

### Working with two graphs

1. Create and fill Graph 1 (options 1, 2, 3).
2. Choose option 6 and switch to Graph 2.
3. Create and fill Graph 2 (options 1, 2, 3).
4. Use option 7 to compare, or option 8 to add.

Options 7 and 8 report "Both Graph 1 and Graph 2 must be created first" if either slot is still empty.

### Comparing graphs (`==`)

Two graphs are **equal** only if they:

- are the same type (both directed or both undirected),
- have the same vertices **in the same order**, and
- have the same edge weights.

Otherwise the program prints that they are not equal and repeats this rule.

### Adding graphs (`+`)

`Graph 1 + Graph 2` produces a new graph:

- **Vertices:** the union of both graphs. Graph 1's vertices come first, then any new vertices from Graph 2.
- **Edge weights:** the weight in Graph 1 plus the weight in Graph 2. A missing edge counts as 0.
- **Type:** the result has the same type as the inputs.

The result is displayed, then you choose where to store it:

```
Store result in:
1. Graph 1 (replaces it)
2. Graph 2 (replaces it)
3. Discard
```

Storing replaces that slot, so you always have at most two graphs.

**Example**

| Graph 1 (undirected) | Graph 2 (undirected) |
|---|---|
| Vertices A, B | Vertices B, C |
| Edge A–B, weight 3 | Edge B–C, weight 4 |

Result of Graph 1 + Graph 2:

```
  A B C 
A 0 3 0 
B 3 0 4 
C 0 4 0 
```

If both graphs also had A–B with weight 3, the result would have A–B with weight 6.

Addition is refused, with an explanation, if:

- one graph is directed and the other is undirected,
- the combined graph would exceed 10 vertices, or
- a summed weight would be too large for an `int`.

### Algorithms

| Algorithm | Works on | Output |
|---|---|---|
| BFS | directed and undirected | Visit order, level by level |
| DFS | directed and undirected | Visit order, depth first |
| Dijkstra | directed and undirected | Shortest distance from the start to every vertex, or `Unreachable` |
| Prim | **undirected only** | MST edges and total weight, or a message if the graph is disconnected |

If you pick Prim on a directed graph, the program prints "Prim's algorithm requires an undirected graph." All algorithms print "Starting vertex not found!" for an unknown start vertex. Every algorithm runs in O(V²) time on the adjacency matrix.

## Rules and Limitations

- **Weights must be positive integers.** A matrix entry of `0` means "no edge", so `add_edge` rejects zero and negative weights.
- **Capacity is 10 vertices per graph** (`graph::MAX`). This also limits the result of `+`.
- **Vertex labels** are read as a single word, so they cannot contain spaces.
- **Two graphs at most**, held in two fixed slots.
- **Menu input must be numbers where numbers are expected.** Typing letters at a numeric prompt puts the input stream in a failed state and the menu loop will keep repeating. Enter digits at menu and weight prompts.
- **Algorithm output goes straight to the console**; the algorithms do not return their results.
- The `edge` class is a standalone value type. The graph stores weights in its matrix and does not use `edge` objects.

## Design Notes

- **Abstract base class and polymorphism:** `graph` has a pure virtual `add_edge`, and both subclasses override it. The menu stores a `graph*` and works on either type without knowing which. `graph` has a virtual destructor, so `delete` through a base pointer is safe.
- **Two-slot design:** `main` keeps `graph* graphs[2]` and uses a reference to the active slot, so the existing menu functions (`vertexMenu`, `edgeMenu`, `algorithmMenu`) take the active `graph*` unchanged.
- **`operator+` as a free function:** `graph` is abstract and cannot be returned by value, so `operator+` returns a newly allocated `graph*` (or `nullptr` if the addition is impossible). The caller owns the result and must `delete` it. `main` does this when you discard the result or replace a slot.
- **Run-time type checks:** `dynamic_cast` is used to tell directed from undirected graphs, both for addition and for guarding Prim. `graph::operator==` compares run-time types with `typeid`, so a directed graph never equals an undirected one.
- **Encapsulation:** the matrix, vertices and counters are private. `set_edge` and `resolve_edge` are protected helpers for subclasses. The rule "positive weight, both vertices exist" lives in one place, `resolve_edge`.
- **Rule of Three:** `vertex` defines its destructor, copy constructor and copy assignment so the static counter stays correct.
- **Operator overloading:** `==`, `<<`, `>>` on the classes, and `+` on graphs.
- **Exceptions:** out-of-range indices throw `std::out_of_range`.
- **const correctness:** read-only member functions are `const`, and algorithms take `const` references.

## Suggested Manual Tests

| Scenario | Expected |
|---|---|
| Edit or display before creating a graph | "Create graph first." |
| Add a duplicate vertex | "Unable to add vertex." |
| Add an 11th vertex | "Unable to add vertex." |
| Add an edge with weight `0` or negative | "Unable to add edge." |
| Add an edge to an unknown vertex | "Unable to add edge." |
| Compare when Graph 2 doesn't exist | "Both Graph 1 and Graph 2 must be created first." |
| Compare two identically built undirected graphs | EQUAL |
| Compare an undirected and a directed graph | NOT equal |
| Add two graphs with overlapping vertices and edges | Shared edge weights are summed |
| Add an undirected graph and a directed graph | Refused with reasons |
| Add two graphs whose combined vertices exceed 10 | Refused with reasons |
| Run Prim on a directed graph | "Prim's algorithm requires an undirected graph." |
| Run Prim on a disconnected undirected graph | "Graph is disconnected." message |
| Run an algorithm with an unknown start vertex | "Starting vertex not found!" |
