#include <bits/stdc++.h>
using namespace std;

int main() {
    freopen("snake_scales_chapter_1_input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int T;
    cin >> T;
    for (int t = 1; t <= T; ++t) {
        int N;
        cin >> N;
        vector<int> A(N);
        for (int i = 0; i < N; ++i) {
            cin >> A[i];
        }
        int max_h = 0;
   
        for (int i = 0; i < N - 1; ++i) {
            int diff = abs(A[i] - A[i + 1]);
            if (diff > max_h) {
                max_h = diff;
            }
        }
    
        cout << "Case #" << t << ": " << max_h << '\n';
    }
    return 0;
}