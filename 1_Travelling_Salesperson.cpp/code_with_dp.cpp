#include <iostream>
#include <vector>
#include <climits>
#include <cstring>
using namespace std;

const int MAXN = 12;
const int INF = INT_MAX;
int dp[1 << MAXN][MAXN]; // dp[mask][pos]
int n;
vector<vector<int>> cost;

int tsp(int mask, int pos) {
    if (mask == (1 << n) - 1) {
        return cost[pos][0]; // return to starting city
    }

    if (dp[mask][pos] != -1) {
        return dp[mask][pos];
    }

    int res = INF;
    for (int city = 0; city < n; city++) {
        if ((mask & (1 << city)) == 0 && cost[pos][city] > 0) {
            int newMask = mask | (1 << city);
            res = min(res, cost[pos][city] + tsp(newMask, city));
        }
    }

    return dp[mask][pos] = res;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        cin >> n;
        cost.assign(n, vector<int>(n));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                cin >> cost[i][j];

        memset(dp, -1, sizeof(dp));
        int result = tsp(1, 0); // start from city 0, mask = 1 (only city 0 visited)
        cout << result << endl;
    }
    return 0;
}
