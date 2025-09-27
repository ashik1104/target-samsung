#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int backtrack(vector<int> b) {
    if (b.size() == 0) return 0;

    int max_score = 0;

    for (size_t i = 0; i < b.size(); i++) {
        int score = 0;

        // Calculate score based on adjacent balloons
        if (i > 0 && i < b.size() - 1)
            score = b[i - 1] * b[i + 1];
        else if (i > 0)
            score = b[i - 1];
        else if (i < b.size() - 1)
            score = b[i + 1];
        else
            score = b[i];

        // Copy and remove the current balloon
        vector<int> temp = b;
        temp.erase(temp.begin() + i);

        // Recursive call for remaining balloons
        score += backtrack(temp);

        max_score = max(max_score, score);
    }

    return max_score;
}

int main() {
    int n;
    cin >> n;

    vector<int> balloons(n);
    for (int i = 0; i < n; i++) {
        cin >> balloons[i];
    }

    int result = backtrack(balloons);
    cout << result << endl;

    return 0;
}
