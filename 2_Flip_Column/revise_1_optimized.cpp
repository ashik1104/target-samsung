#include <iostream>
#include <climits>
#include <cmath>
#include <cstring>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int row, col, k;

int main()
{
    cin >> row >> col >> k;
    unordered_map<string, int> freq;

    for (int r = 0; r < row; r++)
    {
        int zero = 0;
        string pattern = "";
        for (int c = 0; c < col; c++)
        {
            int bit;
            cin >> bit;
            if (bit == 0)
            {
                zero++;
                pattern += '0';
            }
            else
                pattern += '1';
        }
        if (zero <= k and (k - zero) % 2 == 0)
        {
            freq[pattern]++;
        }
    }

    int ans = 0;
    for (auto pr : freq)
    {
        ans = max(ans, pr.second);
    }
    cout << ans << endl;
}