#include <bits/stdc++.h>

using namespace std;

bool BFS(vector<vector<int>> &rGraph, int s, int t, int parent[], int V)
{
    vector<bool> visited(V, false);
    visited[s] = true;
    parent[s] = -1;
    queue<int> q;
    q.push(s);
    while (!q.empty())
    {
        int element = q.front();
        q.pop();
        for (int v = 0; v < V; v++)
        {
            if (!visited[v] && rGraph[element][v] > 0)
            {
                q.push(v);
                parent[v] = element;
                visited[v] = true;
            }
        }
    }

    return visited[t];
}

int solution(vector<vector<int>> &graph, int s, int t)
{
    vector<vector<int>> rGraph(graph.size(), vector<int>(graph.size()));
    for (int i = 0; i < graph.size(); i++)
    {
        for (int j = 0; j < graph.size(); j++)
        {
            rGraph[i][j] = graph[i][j];
        }
    }
    int parent[graph.size()];
    int max_flow = 0;

    while (BFS(rGraph, s, t, parent, graph.size()))
    {
        int path_flow = INT_MAX;
        for (int v = t; v != s; v = parent[v])
        {
            int u = parent[v];
            path_flow = min(path_flow, rGraph[u][v]);
        }

        for (int v = t; v != s; v = parent[v])
        {
            int u = parent[v];
            rGraph[u][v] -= path_flow;
            rGraph[v][u] += path_flow;
        }

        // Add path flow to overall flow
        max_flow += path_flow;
    }

    int max = INT_MIN;
    int index = 0;

    for (int i = 0; i < rGraph.size(); i++)
    {
        for (int j = 0; j < rGraph.size(); j++)
        {
            if (rGraph[i][j] > max)
            {
                //index = i;
                max = rGraph[i][j];
            }
        }
    }
    for (int i = 0; i < rGraph.size(); i++)
    {
        for (int j = 0; j < rGraph.size(); j++)
        {
            if (rGraph[i][j] == max)
            {
                index = i;
                max = rGraph[i][j];
                cout << j << " " << max << endl;
            }
        }
    }

    // cout << index << " " << max << endl;

    return max_flow;
}

int main()
{
    int N, M;
    cin >> N >> M;
    vector<vector<int>> graph(N + 1, vector<int>(N + 1, 0));
    for (int i = 0; i < M; i++)
    {
        int u, v, c;
        cin >> u >> v >> c;
        graph[u][v] = c;
    }
    int s, t;
    cin >> s >> t;
    solution(graph, s, t);
}
