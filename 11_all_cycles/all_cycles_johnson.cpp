#include <iostream>
#include <vector>
#include <stack>
#include <set>
#include <algorithm>
#include <climits>

using namespace std;

const int MAXN = 10;
vector<int> adj[MAXN];
vector<int> blocked, par;
vector<vector<int>> B;
stack<int> path;

int n, m;
vector<int> bestCycle;
int minSum = INT_MAX;

bool circuit(int v, int s) {
    bool foundCycle = false;
    path.push(v);
    blocked[v] = true;

    for (int w : adj[v]) {
        if (w == s) {
            // Found a cycle
            vector<int> cycle;
            stack<int> temp = path;
            int sum = 0;
            while (!temp.empty()) {
                int x = temp.top(); temp.pop();
                sum += x;
                cycle.push_back(x);
            }
            reverse(cycle.begin(), cycle.end());
            cout << "cycle : ";
            for(auto val : cycle)
            {
                cout << val << " ";
            }
            cout << endl;

            if (sum < minSum) {
                minSum = sum;
                bestCycle = cycle;
            }

            foundCycle = true;
        }
        else if (!blocked[w]) {
            if (circuit(w, s)) {
                foundCycle = true;
            }
        }
    }

    if (foundCycle) {
        for (int u : B[v]) {
            if (blocked[u]) blocked[u] = false;
        }
        B[v].clear();
    } else {
        for (int w : adj[v]) {
            if (find(B[w].begin(), B[w].end(), v) == B[w].end()) {
                B[w].push_back(v);
            }
        }
    }

    path.pop();
    return foundCycle;
}

void johnson() {
    blocked.assign(n + 1, false);
    B.assign(n + 1, vector<int>());

    for (int s = 1; s <= n; ++s) {
        circuit(s, s);
        blocked.assign(n + 1, false);
        B.assign(n + 1, vector<int>());
    }
}

int main() {
    cin >> n >> m;
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
    }

    johnson();

    if (!bestCycle.empty()) {
        sort(bestCycle.begin(), bestCycle.end());
        for (int x : bestCycle) cout << x << ' ';
        cout << '\n';
    } else {
        cout << "No cycle found\n";
    }

    return 0;
}

/*
7 10
1 2 1 7 2 3 3 4 3 5 4 1 4 2 5 6 6 7 7 3
*/
