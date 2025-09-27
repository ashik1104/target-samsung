#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
#include <cmath>
#include <cstring>

using namespace std;

int n;
int gate[3];
int people[3];

int solve(int idx, vector<int> order, vector<int> visited)
{
    if (idx >= 3)
        return 0;

    int gp = gate[order[idx]];
    int p = people[order[idx]];

    int cost = 0;
    if (visited[gp] == 0)
    {
        visited[gp] = 1;
        p--;
        cost += 1;
    }

    int l = gp - 1, r = gp + 1;
    bool risk = false;
    while (p)
    {
        while (l >= 1 and visited[l] == 1)
            l--;
        while (r <= n and visited[r] == 1)
            r++;

        if (l >= 1 and r <= n)
        {
            if (gp - l == r - gp)
            {
                if (p == 1)
                {
                    cost += gp - l + 1;
                    risk = true;
                    break;
                }
                else
                {
                    cost += gp - l + 1;
                    cost += r - gp + 1;
                    visited[l] = 1;
                    visited[r] = 1;
                    p -= 2;
                }
            }
            else if (gp - l < r - gp)
            {
                visited[l] = 1;
                cost += gp - l + 1;
                p--;
            }
            else
            {
                visited[r] = 1;
                cost += r - gp + 1;
                p--;
            }
        }
        else if (l >= 1)
        {
            visited[l] = 1;
            cost += gp - l + 1;
            p--;
        }
        else if (r <= n)
        {
            visited[r] = 1;
            cost += r - gp + 1;
            p--;
        }
    }

    if (risk)
    {
        visited[l] = 1;
        int temp1 = solve(idx + 1, order, visited);
        visited[l] = 0;
        visited[r] = 1;
        int temp2 = solve(idx + 1, order, visited);
        cost += min(temp1, temp2);
    }
    else
    {
        cost += solve(idx + 1, order, visited);
    }

    return cost;
}

int main()
{
    cin >> n;
    for (int i = 0; i < 3; i++)
        cin >> gate[i];
    for (int i = 0; i < 3; i++)
        cin >> people[i];

    vector<vector<int>> order = {
        {0, 1, 2},
        {0, 2, 1},
        {1, 0, 2},
        {1, 2, 0},
        {2, 0, 1},
        {2, 1, 0}};

    int ans = INT_MAX;
    for (auto ord : order)
    {
        vector<int> visited(n + 1, 0);
        ans = min(ans, solve(0, ord, visited));
    }

    cout << ans << endl;
}