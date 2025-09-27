#include<iostream>
#include<vector>
#include<cstring>
#include<string>
#include<unordered_map>
#include<climits>
#include<cmath>

using namespace std;

int n;
int hx, hy;
unordered_map<int, pair<int, int>> c_to_pos;
vector<int> visited;
int ans;

void backtrack(int cur, int cnt, int sum)
{
    if(cnt == n)
    {
        sum += abs(hx - c_to_pos[cur].first) + abs(hy - c_to_pos[cur].second);
        ans = min(ans, sum);
        return;
    }

    for(int custo = 1; custo <= n; custo++)
    {   
        if(visited[custo] == 0)
        {
            visited[custo] = 1;
            int x1 = c_to_pos[cur].first;
            int y1 = c_to_pos[cur].second;
            int x2 = c_to_pos[custo].first;
            int y2 = c_to_pos[custo].second;
            backtrack(custo, cnt + 1, sum + abs(x2 - x1) + abs(y2 - y1));
            visited[custo] = 0;
        }
    }
}

void solve(int casee)
{
    cin >> n;
    visited.assign(n + 2, 0);
    c_to_pos.clear();
    for(int i = 0; i < n + 2; i++)
    {
        int x, y;
        cin >> x >> y;
        if(i == 0)
        {
            c_to_pos[i] = {x, y};
        }
        else if (i == 1)
        {
            hx = x;
            hy = y;
        }
        else
        {
            c_to_pos[i - 1] = {x, y};
        }
    }
    ans = INT_MAX;
    backtrack(0, 0, 0);
    cout << "# " << casee << " " << ans << endl;
}

int main()
{
    int t = 10;
    int casee = 1;
    while(t--)
    {
        solve(casee);
        casee++;
    }
    
}