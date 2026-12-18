// Approach: Sum the geometric series over rounds where both players miss to get the first player's winning probability in closed form.
// Time & Space Complexity: O(1) time and O(1) space.
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    double a, b, c, d;
    cin >> a >> b >> c >> d;
    double p = a / b;
    double q = c / d;
    double ans = p / (1 - (1 - p) * (1 - q));
    cout << fixed << setprecision(10) << ans << '\n';
    return 0;
}
