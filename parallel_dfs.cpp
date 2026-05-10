#include <iostream>
#include <vector>
#include <stack>
#include <omp.h>

using namespace std;

class Graph
{
    int V;
    vector< vector<int> > adj;

public:
    Graph(int V)
    {
        this->V = V;
        adj.resize(V);
    }

    void addEdge(int u, int v)
    {
        adj[u].push_back(v);
        adj[v].push_back(u); // Undirected Graph
    }

    void parallelDFS(int start)
    {
        vector<bool> visited(V, false);
        stack<int> s;

        s.push(start);

        cout << "\nDFS Traversal is: ";

        while (!s.empty())
        {
            int node = s.top();
            s.pop();

            if (!visited[node])
            {
                visited[node] = true;
                cout << node << " ";

#pragma omp parallel for
                for (int i = 0; i < adj[node].size(); i++)
                {
                    int neighbor = adj[node][i];

#pragma omp critical
                    {
                        if (!visited[neighbor])
                        {
                            s.push(neighbor);
                        }
                    }
                }
            }
        }

        cout << endl;
    }
};

int main()
{
    int V, E;

    cout << "Enter number of vertices: ";
    cin >> V;

    Graph g(V);

    cout << "Enter number of edges: ";
    cin >> E;

    cout << "Enter edges:\n";

    for (int i = 0; i < E; i++)
    {
        int u, v;
        cin >> u >> v;

        g.addEdge(u, v);
    }

    int start;

    cout << "Enter starting vertex: ";
    cin >> start;

    g.parallelDFS(start);

    return 0;
}
