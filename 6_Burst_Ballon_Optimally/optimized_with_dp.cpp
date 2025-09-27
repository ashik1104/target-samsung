#include <iostream>
#include <cmath>
#include <climits>
#include <cstring>
#include <string>
#include <vector>

using namespace std;

int n;
vector<int> b(35);
int dp[1 << 25];

int solve(int mask)
{
    if (mask == ((1 << n) - 1))
        return 0;
    if (dp[mask] != -1)
        return dp[mask];
    int max_score = 0;
    for (int i = 0; i < n; i++)
    {
        if (mask & (1 << i))
            continue;

        int left = -1;
        for (int pos = i - 1; pos >= 0; pos--)
        {
            if ((mask & (1 << pos)) == 0)
            {
                left = b[pos];
                break;
            }
        }
        int right = -1;
        for (int pos = i + 1; pos < n; pos++)
        {
            if ((mask & (1 << pos)) == 0)
            {
                right = b[pos];
                break;
            }
        }
        int score = 0;
        if(left != -1 and right != -1) score = left * right;
        else if(left != -1) score = left;
        else if(right != -1) score = right;
        else score = b[i];
        int new_mask = mask | (1 << i);
        score += solve(new_mask);
        max_score = max(max_score, score);
    }
    return dp[mask] = max_score;
}

int main()
{
    cin >> n;
    for (int i = 0; i < n; i++)
        cin >> b[i];

    memset(dp, -1, sizeof(dp));
    cout << solve(0) << endl;
}