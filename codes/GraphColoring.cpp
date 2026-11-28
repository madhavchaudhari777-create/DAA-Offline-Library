/*
INPUT / OUTPUT GUIDE - GRAPH COLORING
NO keyboard input is requested in the current code.
The graph is hard-coded as a 4 x 4 adjacency matrix for
vertices A, B, C, D. 1 means an edge exists; 0 means no edge.
The program uses 2 colors: Red and Green.

EXPECTED RESULT:
The program reports that no valid 2-coloring exists for this
graph, because A, B, and C form a triangle (each is connected
to the other two).

NOTE: To test another graph, edit the graph[][] matrix, V,
and M/colors as appropriate. The matrix must represent the
same undirected edges in both directions.
*/

#include <iostream>
#include <string>
using namespace std;

#define V 4
#define M 2

string colors[M] = {"Red", "Green"};

int graph[V][V] = {
    {0, 1, 1, 0},
    {1, 0, 1, 1},
    {1, 1, 0, 1},
    {0, 1, 1, 0}
};

int color[V];

// Check whether the color is safe
bool isSafe(int vertex, int c)
{
    for (int i = 0; i < V; i++)
    {
        if (graph[vertex][i] == 1 && color[i] == c)
        {
            return false;
        }
    }
    return true;
}

// Backtracking function
bool graphColoring(int vertex)
{
    if (vertex == V)
    {
        return true;
    }

    for (int c = 0; c < M; c++)
    {
        if (isSafe(vertex, c))
        {
            color[vertex] = c;

            if (graphColoring(vertex + 1))
            {
                return true;
            }

            // Backtracking
            color[vertex] = -1;
        }
    }

    return false;
}

int main()
{
    for (int i = 0; i < V; i++)
    {
        color[i] = -1;
    }

    cout << "Graph Coloring using Backtracking\n";
    cout << "Number of Colors: " << M << endl;

    if (graphColoring(0))
    {
        cout << "\nSolution Exists:\n";

        for (int i = 0; i < V; i++)
        {
            cout << char('A' + i) << " : "
                 << colors[color[i]] << endl;
        }
    }
    else
    {
        cout << "\nNo solution exists using two colors.\n";
    }

    return 0;
}
