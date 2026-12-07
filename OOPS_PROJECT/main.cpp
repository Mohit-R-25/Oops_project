#include <iostream>
#include <climits>
#include "undirectedgraph.h"
#include "directedgraph.h"
#include "algorithms.h"

using namespace std;

void vertexMenu(graph* g);
void edgeMenu(graph* g);
void algorithmMenu(graph* g);



// Short description of a graph slot, e.g. "Undirected, 3 vertices"
static string describe(const graph* g)
{
    if(g == nullptr)
        return "empty";

    string type = (dynamic_cast<const undirectedgraph*>(g) != nullptr) ? "Undirected" : "Directed";
    return type + ", " + to_string(g->get_vertex_count()) + " vertices";
}

// Weight of the edge u -> v in graph g (0 if either vertex is missing or there is no edge)
static int weightBetween(const graph& g, const string& u, const string& v)
{
    int i = g.find_vertex(u);
    int j = g.find_vertex(v);

    if(i == -1 || j == -1)
        return 0;

    return g.get_edge_weight(i, j);
}

// Graph addition:
//   vertices = union of both graphs' vertices (a's order first, then b's new ones)
//   edge weight = weight in a + weight in b (a missing edge counts as 0)
// Returns a NEW graph the caller must delete, or nullptr if the addition is impossible:
//   - the graphs are of different types (directed vs undirected)
//   - the union has more vertices than a graph can hold
//   - a summed weight would overflow int
// (Returns a pointer because graph is abstract and cannot be returned by value.)
graph* operator+(const graph& a, const graph& b)
{
    bool aUndirected = dynamic_cast<const undirectedgraph*>(&a) != nullptr;
    bool bUndirected = dynamic_cast<const undirectedgraph*>(&b) != nullptr;

    if(aUndirected != bUndirected)
        return nullptr;

    graph* result;
    if(aUndirected)
        result = new undirectedgraph();
    else
        result = new directedgraph();

    // Union of vertices
    for(int i = 0; i < a.get_vertex_count(); i++)
        result->add_vertex(a.get_vertex_label(i));

    for(int i = 0; i < b.get_vertex_count(); i++)
    {
        string label = b.get_vertex_label(i);

        if(result->find_vertex(label) == -1 && !result->add_vertex(label))
        {
            delete result;      // too many vertices
            return nullptr;
        }
    }

    // Sum of edge weights
    int n = result->get_vertex_count();

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            string u = result->get_vertex_label(i);
            string v = result->get_vertex_label(j);

            int w1 = weightBetween(a, u, v);
            int w2 = weightBetween(b, u, v);

            if(w1 > INT_MAX - w2)
            {
                delete result;  // overflow
                return nullptr;
            }

            if(w1 + w2 > 0)
                result->add_edge(u, v, w1 + w2);
        }
    }

    return result;
}

int main()
{
    graph* graphs[2] = {nullptr, nullptr};   // at most two graphs
    int active = 0;                           // index of the graph being edited

    int choice;

    do
    {
        graph*& g = graphs[active];           // the active graph (alias to its slot)

        cout << "\n========== GRAPH THEORY EXPLORER ==========\n";
        cout << "Active: Graph " << active + 1 << " (" << describe(g) << ")\n";
        cout << "1. Create Graph\n";
        cout << "2. Vertex Operations\n";
        cout << "3. Edge Operations\n";
        cout << "4. Display Graph\n";
        cout << "5. Graph Algorithms\n";
        cout << "6. Switch Active Graph\n";
        cout << "7. Compare Graphs (==)\n";
        cout << "8. Add Graphs (+)\n";
        cout << "9. Exit\n";

        cout << "Choice : ";
        cin >> choice;

        switch(choice)
        {
        case 1:
        {
            int type;

            cout << "\n1. Undirected Graph\n";
            cout << "2. Directed Graph\n";
            cout << "Choice : ";

            cin >> type;

            if(type != 1 && type != 2)
            {
                cout << "Invalid choice.\n";
                break;
            }

            delete g;

            if(type == 1)
                g = new undirectedgraph();
            else
                g = new directedgraph();

            cout << "Graph " << active + 1 << " Created Successfully.\n";

            break;
        }

        case 2:

            if(g == nullptr)
                cout<<"Create graph first.\n";
            else
                vertexMenu(g);

            break;

        case 3:

            if(g == nullptr)
                cout<<"Create graph first.\n";
            else
                edgeMenu(g);

            break;

        case 4:

            if(g == nullptr)
                cout<<"Create graph first.\n";
            else
                g->display();

            break;

        case 5:

            if(g == nullptr)
                cout<<"Create graph first.\n";
            else
                algorithmMenu(g);

            break;

        case 6:
        {
            int which;

            cout << "\nSwitch to which graph?\n";
            cout << "1. Graph 1 (" << describe(graphs[0]) << ")\n";
            cout << "2. Graph 2 (" << describe(graphs[1]) << ")\n";
            cout << "Choice : ";

            cin >> which;

            if(which == 1 || which == 2)
            {
                active = which - 1;
                cout << "Graph " << which << " is now active.\n";
            }
            else
                cout << "Invalid choice.\n";

            break;
        }

        case 7:

            if(graphs[0] == nullptr || graphs[1] == nullptr)
                cout << "Both Graph 1 and Graph 2 must be created first.\n";
            else if(*graphs[0] == *graphs[1])
                cout << "Graph 1 and Graph 2 are EQUAL.\n";
            else
                cout << "Graph 1 and Graph 2 are NOT equal.\n"
                     << "(Equal means: same type, same vertices in the same order, same edge weights.)\n";

            break;

        case 8:
        {
            if(graphs[0] == nullptr || graphs[1] == nullptr)
            {
                cout << "Both Graph 1 and Graph 2 must be created first.\n";
                break;
            }

            graph* sum = *graphs[0] + *graphs[1];

            if(sum == nullptr)
            {
                cout << "Cannot add these graphs. Possible reasons:\n";
                cout << " - one is directed and the other is undirected\n";
                cout << " - the combined graph would have more than the maximum number of vertices\n";
                cout << " - a summed edge weight is too large\n";
                break;
            }

            cout << "\nResult of Graph 1 + Graph 2:\n";
            sum->display();

            int store;

            cout << "\nStore result in:\n";
            cout << "1. Graph 1 (replaces it)\n";
            cout << "2. Graph 2 (replaces it)\n";
            cout << "3. Discard\n";
            cout << "Choice : ";

            cin >> store;

            if(store == 1 || store == 2)
            {
                delete graphs[store - 1];
                graphs[store - 1] = sum;
                cout << "Result stored in Graph " << store << ".\n";
            }
            else
            {
                delete sum;
                cout << "Result discarded.\n";
            }

            break;
        }

        case 9:

            cout<<"Goodbye.\n";
            break;

        default:

            cout<<"Invalid choice.\n";
        }

    }while(choice!=9);

    delete graphs[0];
    delete graphs[1];

    return 0;
}



void vertexMenu(graph* g)
{
    int choice;

    cout<<"\nVertex Menu\n";
    cout<<"1. Add Vertex\n";
    cout<<"2. Back\n";

    cout << "Choice : ";
    cin>>choice;

    switch(choice)
    {
    case 1:
    {
        string label;

        cout<<"Vertex : ";
        cin>>label;

        if(g->add_vertex(label))
            cout<<"Vertex Added.\n";
        else
            cout<<"Unable to add vertex.\n";

        break;
    }

    case 2:
        return;

    default:
        cout<<"Invalid Choice.\n";
    }
}

void edgeMenu(graph* g)
{
    int choice;

    cout<<"\nEdge Menu\n";
    cout<<"1. Add Edge\n";
    cout<<"2. Back\n";

    cout << "Choice : ";
    cin>>choice;

    switch(choice)
    {
    case 1:
    {
        string src,dst;
        int weight;

        cout<<"Source : ";
        cin>>src;

        cout<<"Destination : ";
        cin>>dst;

        cout<<"Weight : ";
        cin>>weight;

        if(g->add_edge(src,dst,weight))
            cout<<"Edge Added.\n";
        else
            cout<<"Unable to add edge.\n";

        break;
    }

    case 2:
        return;

    default:
        cout<<"Invalid Choice.\n";
    }
}

void algorithmMenu(graph* g)
{
    int choice;

    cout<<"\nAlgorithms\n";
    cout<<"1. BFS\n";
    cout<<"2. DFS\n";
    cout<<"3. Dijkstra\n";
    cout<<"4. Prim\n";
    cout<<"5. Back\n";

    cout << "Choice : ";
    cin>>choice;

    string start;

    switch(choice)
    {
    case 1:

        cout<<"Start Vertex : ";
        cin>>start;

        BFS(*g,start);

        break;

    case 2:

        cout<<"Start Vertex : ";
        cin>>start;

        DFS(*g,start);

        break;

    case 3:

        cout<<"Start Vertex : ";
        cin>>start;

        Dijkstra(*g,start);

        break;

    case 4:
    {
        // Prim's algorithm only accepts undirectedgraph
        const undirectedgraph* ug = dynamic_cast<const undirectedgraph*>(g);

        if(ug == nullptr)
        {
            cout<<"Prim's algorithm requires an undirected graph.\n";
            break;
        }

        cout<<"Start Vertex : ";
        cin>>start;

        Prim(*ug,start);

        break;
    }

    case 5:

        return;

    default:

        cout<<"Invalid Choice.\n";
    }
}
