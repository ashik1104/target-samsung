#include<iostream>
#include<vector>
#include<string>
#include<unordered_map>

using namespace std;

int  row, col, k;

int main()
{
    cin >> row >> col >> k;
    unordered_map<string, int> freq;

    for(int r = 0; r < row; r++)
    {
        string pattern = "";
        int zeros = 0;
        for(int c = 0; c < col; c++)
        {
            int bit;
            cin >> bit;
            if(bit == 0) zeros++;
            pattern += '0' + bit;
        }
        if(zeros <= k and (k - zeros) % 2 == 0) freq[pattern]++;
    }

    int res = 0;
    for(auto p : freq) res = max(res, p.second);
    cout << res << endl;
}