#include <iostream>
#include <vector>

using namespace std;
int n;
int grid[15][15];
vector<int> visited(15);
int answer;

void backtrack(int cur, int count, int sum)
{
    if (count == n - 1)
    {
        sum += grid[cur][0];
        answer = min(answer, sum);
        return;
    }

    for (int i = 1; i < n; i++)
    {
        if (visited[i] == 0)
        {
            visited[i] = 1;
            backtrack(i, count + 1, sum + grid[cur][i]);
            visited[i] = 0;
        }
    }
}

void solve()
{
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        visited[i] = 0;
        for (int j = 0; j < n; j++)
        {
            cin >> grid[i][j];
        }
    }
    answer = 1e9;
    backtrack(0, 0, 0);
    cout << answer << endl;
}

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        solve();
    }
}