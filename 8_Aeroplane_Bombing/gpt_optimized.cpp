#include <iostream>
#include <climits>
#include <vector>
#include <cstring>

using namespace std;

int n;
int grid[50][5];
int dp[51][5][2][6];  // x, y, bomb_used, bomb_zone_time

vector<int> dir = {-1, 0, 1};

int solve(int x, int y, bool bomb_used, int bomb_zone_time) {
    if (x < 0 || y < 0 || y >= 5) return 0;

    if (grid[x][y] == 2 && bomb_zone_time >= 5)
        return 0;  // enemy active, game over

    int &res = dp[x][y][bomb_used][bomb_zone_time];
    if (res != -1) return res;

    int max_coin = 0;

    for (int d : dir) {
        int nx = x - 1;
        int ny = y + d;
        if (nx >= 0 && ny >= 0 && ny < 5) {
            int next_bomb_zone = bomb_used ? bomb_zone_time + 1 : 0;

            if (grid[nx][ny] == 1) {
                max_coin = max(max_coin, 1 + solve(nx, ny, bomb_used, next_bomb_zone));
            } else if (grid[nx][ny] == 0) {
                max_coin = max(max_coin, solve(nx, ny, bomb_used, next_bomb_zone));
            } else if (grid[nx][ny] == 2) {
                // Option 1: Use bomb now (if not used)
                if (!bomb_used)
                    max_coin = max(max_coin, solve(nx, ny, true, 1));
                
                // Option 2: Skip this path — just don’t recurse
                if (bomb_used && bomb_zone_time < 5)
                    max_coin = max(max_coin, solve(nx, ny, true, bomb_zone_time + 1));
            }
        }
    }

    return res = max_coin;
}

int main() {
    int t;
    cin >> t;
    for (int test_case = 1; test_case <= t; test_case++) {
        cin >> n;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < 5; j++)
                cin >> grid[i][j];

        memset(dp, -1, sizeof(dp));

        int result = solve(n, 2, false, 0);
        cout << "#" << test_case << " " << result << endl;
    }
    return 0;
}
