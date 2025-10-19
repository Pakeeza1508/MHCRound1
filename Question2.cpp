#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <cmath>
#include <cstdio>
bool check(long long h, int n, const std::vector<long long>& a) {
    if (n == 0) {
        return true;
    }
    
    // Iterate through platforms, grouping them into contiguous blocks.
    // A block consists of adjacent platforms reachable with ladder `h`.
    for (int i = 0; i < n; ) {
        long long min_height_in_block = a[i];
        
        int j = i;
        // Extend the current block as long as the next platform is reachable.
        while (j + 1 < n && std::abs(a[j + 1] - a[j]) <= h) {
            j++;
            min_height_in_block = std::min(min_height_in_block, a[j]);
        }
        
        // This block (from index i to j) must be reachable from the ground.
        // This is only possible if the lowest platform in the block can be reached.
        if (min_height_in_block > h) {
            return false;
        }
        
        // Move to the start of the next block.
        i = j + 1;
    }
    
    return true;
}

void solve() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    // Binary search for the minimum required ladder height `h`.
    // The search space is from 0 to a safe upper bound (max possible height + margin).
    long long low = 0, high = 1'000'000'001, ans = high;
    
    while (low <= high) {
        long long mid = low + (high - low) / 2;
        if (check(mid, n, a)) {
            // This height `mid` works. Try for a smaller one.
            ans = mid;
            high = mid - 1;
        } else {
            // This height `mid` is not enough. Need a larger ladder.
            low = mid + 1;
        }
    }
    
    std::cout << ans << std::endl;
}

int main() {
    // Redirect standard I/O to files as required.
    freopen("snake_scales_chapter_2_input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    // Fast I/O for performance.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t;
    std::cin >> t;
    for (int i = 1; i <= t; ++i) {
        std::cout << "Case #" << i << ": ";
        solve();
    }

    return 0;
}