#include <iostream>
#include <vector>
#include <queue>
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

    void parallelBFS(int start)
    {
        vector<bool> visited(V, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "\nParallel BFS Traversal: ";

        while (!q.empty())
        {
            int size = q.size();
            vector<int> currentLevel;

            for (int i = 0; i < size; i++)
            {
                int node = q.front();
                q.pop();

                currentLevel.push_back(node);
                cout << node << " ";
            }

#pragma omp parallel for
            for (int i = 0; i < currentLevel.size(); i++)
            {
                int node = currentLevel[i];

                for (int j = 0; j < adj[node].size(); j++)
                {
                    int neighbor = adj[node][j];

#pragma omp critical
                    {
                        if (!visited[neighbor])
                        {
                            visited[neighbor] = true;
                            q.push(neighbor);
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

    cout << "Enter number of edges: ";
    cin >> E;

    Graph g(V);

    cout << "Enter edges (u v):\n";

    for (int i = 0; i < E; i++)
    {
        int u, v;
        cin >> u >> v;
        g.addEdge(u, v);
    }

    int start;

    cout << "Enter starting vertex for BFS: ";
    cin >> start;

    g.parallelBFS(start);

    return 0;
}
