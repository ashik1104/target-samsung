#include<iostream>
#include<vector>
#include<queue>
#include<tuple>
#include<string>
#include<cstring>

using namespace std;

// up, down, left, right
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

int opposite[] = {1, 0, 3, 2}; 

vector<int> pipe_dir[8] = {
    {},
    {0, 1, 2, 3},
    {0, 1},
    {2, 3},
    {0, 3},
    {1, 3},
    {1, 2},
    {0, 2}
};

bool can_enter_from(int pipe_type, int the_opposite_dir)
{
    for(auto d : pipe_dir[pipe_type])
    {
        if(d == the_opposite_dir)
        {
            return true;
        }
    }
    return false;
}

int bfs(vector<vector<int>> &map, int row, int col, int sx, int sy, int lenght)
{
    int visited[row][col];
    memset(visited, 0, sizeof(visited));
    queue<tuple<int, int, int>> q;
    q.push({sx, sy, 1});
    visited[sx][sy] = 1;
    int count = 1;

    while(!q.empty())
    {
        // auto [x, y, l] = q.front();
        int x, y, l;
        tie(x, y, l) = q.front();
        q.pop();

        if (l >= lenght) continue;
        int cur_type = map[x][y];

        for(auto dir : pipe_dir[cur_type])
        {
            int nx = x + dx[dir];
            int ny = y + dy[dir];
            if(nx < 0 or ny < 0 or nx >= row or ny >= col) continue;
            if(visited[nx][ny] == 1) continue;
            int next_type = map[nx][ny];
            if(next_type == 0) continue;

            if(can_enter_from(next_type, opposite[dir]))
            {
                visited[nx][ny] = 1;
                count++;
                q.push({nx, ny, l + 1});
            }
        }
    }
    return count;
}

void solve()
{
    int row, col, start_x, start_y, length;
    cin >> row >> col >> start_x >> start_y >> length;
    vector<vector<int>> map(row, vector<int> (col));
    for(int i = 0; i < row; i++)
    {
        for(int j = 0; j < col; j++)
        {
            cin >> map[i][j];
        }
    }
    int count = bfs(map, row, col, start_x, start_y, length);
    cout << count << endl;
}

int main()
{
    int t;
    cin >> t;
    while(t--)
    {
        solve();
    }
}