/*
A binary matrix of nxm was given, you have to toggle any column k number of times so that you can get the maximum number of rows that have all values equal after some number of flips.
This is the actual statement.
*/

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

int row, col, k;

int main()
{
    cin >> row >> col >> k;
    unordered_map<string, int> freq;

    for (int r = 0; r < row; r++)
    {
        string pattern = "";
        bool do_flip = false;
        for (int c = 0; c < col; c++)
        {
            int bit;
            cin >> bit;
            if (c == 0 and bit == 1)
                do_flip = true;

            if (do_flip)
                pattern += bit == 1 ? '0' : '1';
            else
                pattern += '0' + bit;
        }
        freq[pattern]++;
    }

    int res = 0;
    for (auto p : freq)
    {
        int zeros = 0;
        int ones = 0;
        for(auto c : p.first)
        {
            if(c == '0') zeros++;
            else ones++;
        }   
        if(zeros <= k and (k - zeros) % 2 == 0) res = max(res, p.second);
        if(ones <= k and (k - ones) % 2 == 0) res = max(res, p.second);
    }

    cout << res << endl;
}