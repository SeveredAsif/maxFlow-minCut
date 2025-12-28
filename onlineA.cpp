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

vector<bool> BFS2(vector<vector<int>> &rGraph, int s, int t, int parent[], int V)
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

    return visited;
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

    vector<bool> ans = BFS2(rGraph, s, t, parent, graph.size());
    vector<int> ans1, ans2;
    return max_flow;
}

int main()
{
    int M, N;
    cin >> N >> M;
    vector<vector<int>> graph(M + N + 2, vector<int>(M + N + 2, 0));
    for (int i = 0; i < M; i++)
    {
        int a;
        char c;
        scanf("%d%c", &a, &c);
        int b;
        if (c != '\n')
        {
            while (1)
            {
                scanf("%d%c", &b, &c);
                if (c == '\n')
                {
                    graph[a - 1][M+ b - 1] = 1;
                    break;
                }
                graph[a - 1][M + b - 1] = 1;
            }
        }
    }
    for (int i = 0; i < graph.size(); i++)
    {
        for (int j = 0; j < graph.size(); j++)
        {
            cout << graph[i][j] << " ";
        }
        cout << endl;
    }

    for (int i = 0; i < M; i++)
    {
        graph[M + N][i] = 1;
    }

    for (int j = 0; j < N; j++)
    {
        graph[j + M][M + N + 1] = 1;
    }
    // int s, t;
    // cin >> s >> t;
    cout << solution(graph, M + N, M + N + 1);
}
