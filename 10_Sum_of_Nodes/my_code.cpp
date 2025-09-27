#include <iostream>
#include <string>

using namespace std;

int to_num(string temp)
{
    int num = 0;
    for (int i = 0; i < temp.size(); i++)
    {
        num = num * 10 + int(temp[i] - 48);
    }
    return num;
}

int main()
{
    int k;
    cin >> k;
    string s;
    cin >> s;

    int n = s.size();
    int i = 0;
    int level = -1;
    int sum = 0;

    while (i < n)
    {
        if (s[i] == '(')
        {
            level++;
            i++;
        }
        else if (s[i] == ')')
        {
            level--;
            i++;
        }
        else if (level == k)
        {
            string temp = "";
            while (i < n and s[i] != '(' and s[i] != ')')
            {
                temp.push_back(s[i]);
                i++;
            }
            int cur = to_num(temp);
            sum += cur;
        }
        else
        {
            i++;
        }
    }

    cout << sum << endl;
}