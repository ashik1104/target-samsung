#include<iostream>
#include<climits>
#include<cmath>
#include<cstring>
#include<string>
#include<vector>
#include<algorithm>

using namespace std;

int n, m;
vector<int> adj_list[15];
vector<int> best_cycle;
int color[15];
int parent[15];
int high = INT_MAX;

void dfs(int u)
{
    color[u] = 1;
    for(auto v : adj_list[u])
    {
        if(color[v] == 1)
        {
            vector<int> cycle = {v};
            int sum = v;
            for(int node = u; node != v; node = parent[node])
            {
                cycle.push_back(node);
                sum += node;

            }
            if(sum < high)
            {
                best_cycle = cycle;
                high = sum;
            }
        }
        else
        {
            parent[v] = u;
            dfs(v);
        }
    }
    color[u] = 2;
}

int main()
{
    cin >> n >> m;
    for(int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        adj_list[u].push_back(v);
    }

    for(int i = 1; i <= n; i++)
    {
        if(color[i] != 2)
        {
            dfs(i);
        }
    }

    sort(best_cycle.begin(), best_cycle.end());
    for(auto x : best_cycle)
    {
        cout << x << " ";
    }
    cout << endl;
}