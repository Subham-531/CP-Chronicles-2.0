// Approach: Group positions by their first letter; for every offset, count the distinct second letters reachable from those positions and keep the best offset for each first letter.
// Time & Space Complexity: O(n^2) time and O(n) space, where n is the string length.
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    string s;
    cin >> s;
    int n = (int)s.size();
    vector<vector<int>> pos(26);
    for (int i = 0; i < n; ++i) pos[s[i] - 'a'].push_back(i);
    int ans = 0;
    for (int c = 0; c < 26; ++c) {
        int best = 0;
        for (int d = 1; d < n; ++d) {
            bool seen[26] = {};
            int cnt = 0;
            for (int i : pos[c]) {
                if (i + d < n && !seen[s[i + d] - 'a']) {
                    seen[s[i + d] - 'a'] = true;
                    ++cnt;
                }
            }
            best = max(best, cnt);
        }
        ans += best;
    }
    cout << fixed << setprecision(10) << (double)ans / n << '\n';
    return 0;
}
