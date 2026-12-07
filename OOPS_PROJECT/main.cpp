#include <iostream>
#include "undirectedgraph.h"
#include "directedgraph.h"
#include "algorithms.h"

using namespace std;

void vertexMenu(graph* g);
void edgeMenu(graph* g);
void algorithmMenu(graph* g);

int main()
{
    graph* g = nullptr;

    int choice;

    do
    {
        cout << "\n========== GRAPH THEORY EXPLORER ==========\n";
        cout << "1. Create Graph\n";
        cout << "2. Vertex Operations\n";
        cout << "3. Edge Operations\n";
        cout << "4. Display Graph\n";
        cout << "5. Graph Algorithms\n";
        cout << "6. Exit\n";

        cout << "Choice : ";
        cin >> choice;

        switch(choice)
        {
        case 1:
        {
            int type;

            cout << "\n1. Undirected Graph\n";
            cout << "2. Directed Graph\n";

            cin >> type;

            delete g;

            if(type == 1)
                g = new undirectedgraph();
            else
                g = new directedgraph();

            cout << "Graph Created Successfully.\n";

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

            cout<<"Goodbye.\n";
            break;

        default:

            cout<<"Invalid choice.\n";
        }

    }while(choice!=6);

    delete g;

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

        cout<<"Start Vertex : ";
        cin>>start;

        Prim(*g,start);

        break;

    case 5:

        return;

    default:

        cout<<"Invalid Choice.\n";
    }
}
