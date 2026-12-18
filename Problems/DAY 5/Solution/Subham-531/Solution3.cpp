// Approach: Precompute the probability that all segments covering each position are absent, then run DP that partitions the array at segment endpoints, combining that all-absent factor with transitions from earlier positions.
// Time & Space Complexity: O(n log MOD + m) time and O(n + m) space.
#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353;
long long modpow(long long a, long long e = MOD - 2) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int,long long>>> endAt(n + 1);
    vector<long long> all(n + 2, 1);
    for (int i = 0; i < m; ++i) {
        int l, r;
        long long p, q;
        cin >> l >> r >> p >> q;
        long long prob = p * modpow(q) % MOD;
        long long absent = (1 - prob + MOD) % MOD;
        long long ratio = prob * modpow(absent) % MOD;
        endAt[r].push_back({l, ratio});
        all[l] = all[l] * absent % MOD;
        if (r + 1 <= n) all[r + 1] = all[r + 1] * modpow(absent) % MOD;
    }
    for (int i = 1; i <= n; ++i) all[i] = all[i] * all[i - 1] % MOD;
    vector<long long> dp(n + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= n; ++i) {
        long long sum = 0;
        for (auto [l, ratio] : endAt[i]) {
            sum = (sum + dp[l - 1] * ratio) % MOD;
        }
        dp[i] = all[i] * sum % MOD;
    }
    cout << dp[n] << '\n';
    return 0;
}
