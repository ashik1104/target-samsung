#include <iostream>
#include <climits>
#include <cmath>
#include <cstring>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

int dist(int l, int r, int g)
{
    // if gate on the left side
    if (g <= l)
    {
        int d = r - g + 1;
        int res = (d * (d + 1)) / 2;
        int extra = l - g;
        res -= (extra * (extra + 1)) / 2;
        return res;
    }
    // if gate on the right side
    else if (g >= r)
    {
        int d = g - l + 1;
        int res = (d * (d + 1)) / 2;
        int extra = g - r;
        res -= (extra * (extra + 1)) / 2;
        return res;
    }

    // gate is in the middle
    int d1 = g - l + 1;
    int res = (d1 * (d1 + 1)) / 2;
    int d2 = r - g + 1;
    res += (d2 * (d2 + 1)) / 2;
    res--;
    return res;
}

int main()
{
    int n;
    cin >> n;
    int gate[3];
    int people[3];
    int tfm = 0;
    for (int i = 0; i < 3; i++)
    {
        cin >> gate[i];
    }
    for(int i = 0; i < 3; i++)
    {
        cin >> people[i];
        tfm += people[i];
    }

    int ans = INT_MAX;

    for (int i = 1; (i + tfm - 1) <= n; i++)
    {
        for (int j = i + people[0]; (j + people[1] + people[2] - 1) <= n; j++)
        {
            for (int k = j + people[1]; (k + people[2] - 1) <= n; k++)
            {
                int cur = dist(i, i + people[0] - 1, gate[0]);
                cur += dist(j, j + people[1] - 1, gate[1]);
                cur += dist(k, k + people[2] - 1, gate[2]);
                ans = min(ans, cur);
            }
        }
    }

    cout << ans << endl;
}