#include <bits/stdc++.h>
using namespace std;

int main() {
    freopen("narrowing_down_input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int T;
    cin >> T;
    for (int t = 1; t <= T; t++) {
        int N;
        cin >> N;
        vector<int> A(N + 1);
        for (int i = 1; i <= N; i++) {
            cin >> A[i];
        }
        vector<int> S(N + 1, 0);
        for (int i = 1; i <= N; i++) {
            S[i] = S[i - 1] ^ A[i];
        }
        map<int, int> mp;
        for (int i = 0; i <= N; i++) {
            mp[S[i]]++;
        }
        long long sub = 0;
        for (auto& p : mp) {
            long long m = p.second;
            sub += m * (m * m - 1) / 6;
        }
        long long total = (long long) N * (N + 1) * (N + 2) / 6;
        long long ans = total - sub;
        cout << "Case #" << t << ": " << ans << '\n';
    }
    return 0;
}