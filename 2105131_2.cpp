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
    // for (int i = 1; i < graph.size(); i++)
    // {
    //     if (ans[i] == true)
    //     {
    //         ans1.push_back(i);
    //     }
    //     else
    //     {
    //         ans2.push_back(i);
    //     }
    // }

    // cout << "[ {";

    // for (int i = 0; i < ans1.size(); i++)
    // {
    //     if (i != ans1.size() - 1)
    //     {
    //         cout << ans1[i] << ",";
    //     }
    //     else
    //     {
    //         cout << ans1[i] << "}, {";
    //     }
    // }
    // for (int i = 0; i < ans2.size(); i++)
    // {
    //     if (i != ans2.size() - 1)
    //     {
    //         cout << ans2[i] << ",";
    //     }
    //     else
    //     {
    //         cout << ans2[i] << "} ]" << endl;
    //     }
    // }
    // int max = INT_MIN;
    // int index = 0;

    // cout << index << " " << max << endl;

    return max_flow;
}

int main()
{
    int m, n;
    cin >> m >> n;
    vector<int> man[m];
    vector<int> woman[n];
    for (int i = 0; i < m; i++)
    {
        int a, b, c;
        cin >> a >> b >> c;
        man[i].push_back(a);
        man[i].push_back(b);
        man[i].push_back(c);
    }
    for (int i = 0; i < n; i++)
    {
        int a, b, c;
        cin >> a >> b >> c;
        woman[i].push_back(a);
        woman[i].push_back(b);
        woman[i].push_back(c);
    }
    vector<vector<int>> graph(m + n + 2, vector<int>(m + n + 2, 0));
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (abs(man[i][0] - woman[j][0]) <= 10 && man[i][2] == woman[j][2] && abs(man[i][1] - woman[j][1]) <= 5)
            {
                graph[i][j + m] = 1;
            }
        }
    }

    for (int i = 0; i < m; i++)
    {
        graph[m + n][i] = 1;
    }

    for (int j = 0; j < n; j++)
    {
        graph[j + m][m + n + 1] = 1;
    }
    // int s, t;
    // cin >> s >> t;
    cout << solution(graph, m + n, m + n + 1);
}
