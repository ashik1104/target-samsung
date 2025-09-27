// include all 

#include <iostream>
#include <climits>
#include <cmath>
#include <cstring>
#include <string>
#include <vector>
#include <queue>
#include <tuple>
#include <algorithm>

using namespace std;

int row, col, sx, sy, l; // take variables
int map[100][100]; 

// up, down, left, right
int drow[] = {-1, 1, 0, 0};
int dcol[] = {0, 0, -1, 1};

int opposite[] = {1, 0, 3, 2}; // opposite of each dir

vector<int> pipe_dir[8] = {
    {},
    {0, 1, 2, 3},
    {0, 1},
    {2, 3},
    {0, 3},
    {1, 3},
    {1, 2},
    {0, 2}};

bool can_come_from(int x, int y, int opposite_dir)
{
    int p_type = map[x][y];
    for (auto d : pipe_dir[p_type])
    {
        if (d == opposite_dir)
            return true;
    }
    return false;
}

int bfs()
{
    int visited[100][100]; 
    memset(visited, 0, sizeof(visited));
    queue<tuple<int, int, int>> q;
    q.push({sx, sy, 1}); // carefully look at the first push.
    visited[sx][sy] = 1;
    int count = 1; // initial count

    while (!q.empty())
    {
        int x, y, len;
        tie(x, y, len) = q.front();
        q.pop();
        if (len >= l) // look at this
            continue;
        int p_type = map[x][y]; // look at this

        for (auto d : pipe_dir[p_type])
        {
            int nx = x + drow[d];
            int ny = y + dcol[d];
            if (nx < 0 or nx >= row or ny < 0 or ny >= col)
                continue;
            if (visited[nx][ny])
                continue;
            if (can_come_from(nx, ny, opposite[d])) // need to pass opposite of d
            {
                visited[nx][ny] = 1;
                count++;
                q.push({nx, ny, len + 1});
            }
        }
    }
    return count;
}

void solve()
{
    cin >> row >> col >> sx >> sy >> l;
    for (int i = 0; i < row; i++)
    {
        for (int j = 0; j < col; j++)
        {
            cin >> map[i][j];
        }
    }
    cout << bfs() << endl;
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