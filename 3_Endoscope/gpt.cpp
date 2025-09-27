#include <bits/stdc++.h>
#include<tuple>
using namespace std;

// Directions: UP, DOWN, LEFT, RIGHT
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};
// Opposite directions: 0<->1, 2<->3
int opposite[] = {1, 0, 3, 2};

// Pipe direction mapping
vector<int> pipe_dirs[8] = {
    {},           // 0 - no pipe
    {0, 1, 2, 3}, // 1 - all directions
    {0, 1},       // 2 - up, down
    {2, 3},       // 3 - left, right
    {0, 3},       // 4 - up, right
    {1, 3},       // 5 - down, right
    {1, 2},       // 6 - down, left
    {0, 2}        // 7 - up, left
};

int bfs(vector<vector<int>> &grid, int N, int M, int R, int C, int L)
{
    vector<vector<bool>> visited(N, vector<bool>(M, false));
    queue<tuple<int, int, int>> q; // (x, y, time)
    q.push({R, C, 1});
    visited[R][C] = true;
    int count = 1;

    while (!q.empty())
    {
        int x, y, t;
        // auto [x, y, t] = q.front();
        tie(x, y, t) = q.front();
        q.pop();

        if (t >= L)
            continue;

        int curr_type = grid[x][y];

        for (int dir : pipe_dirs[curr_type])
        {
            int nx = x + dx[dir];
            int ny = y + dy[dir];

            if (nx < 0 || ny < 0 || nx >= N || ny >= M)
                continue;
            if (visited[nx][ny])
                continue;
            int next_type = grid[nx][ny];
            if (next_type == 0)
                continue;

            // Check if next pipe allows entry from the opposite direction
            if (find(pipe_dirs[next_type].begin(), pipe_dirs[next_type].end(), opposite[dir]) != pipe_dirs[next_type].end())
            {
                visited[nx][ny] = true;
                q.push({nx, ny, t + 1});
                count++;
            }
        }
    }

    return count;
}

int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        int N, M, R, C, L;
        cin >> N >> M >> R >> C >> L;
        vector<vector<int>> grid(N, vector<int>(M));
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < M; ++j)
                cin >> grid[i][j];

        cout << bfs(grid, N, M, R, C, L) << "\n";
    }
    return 0;
}
