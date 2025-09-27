#include <iostream>
#include <vector>
#include <climits>
#include <cstring>

using namespace std;

int row, col, k, res;
int mat[20][20];

void solve(int c, int k)
{
    if (k == 0)
    {
        int cnt = 0;
        for (int r = 0; r < row; r++)
        {
            bool all_one = true;
            for (int c = 0; c < col; c++)
            {
                if (mat[r][c] != 1)
                {
                    all_one = false;
                    break;
                }
            }
            if (all_one)
                cnt++;
        }
        res = max(res, cnt);
        return;
    }
    else if (c == col and k > 0)
    {
        return;
    }

    // not flip col c
    solve(c + 1, k);

    // flip col c
    for (int f = 1; f <= k; f++)
    {
        if (f & 1)
        {
            for (int r = 0; r < row; r++)
            {
                mat[r][c] = mat[r][c] == 1 ? 0 : 1;
            }
            solve(c + 1, k - f);
            for (int r = 0; r < row; r++)
            {
                mat[r][c] = mat[r][c] == 1 ? 0 : 1;
            }
        }
        else
        {
            solve(c + 1, k - f);
        }
    }
}

int main()
{
    cin >> row >> col >> k;
    for (int i = 0; i < row; i++)
    {
        for (int j = 0; j < col; j++)
        {
            cin >> mat[i][j];
        }
    }

    solve(0, k);
    cout << res << endl;
}