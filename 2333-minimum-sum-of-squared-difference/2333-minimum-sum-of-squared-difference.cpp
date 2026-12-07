#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

class Solution {
public:
    long long minSumSquareDiff(vector<int>& nums1, vector<int>& nums2, int k1, int k2) {
        int n = static_cast<int>(nums1.size());
        long long k = static_cast<long long>(k1) + static_cast<long long>(k2);

        int maxDiff = 0;
        vector<int> diffs(n);
        for (int i = 0; i < n; ++i) {
            diffs[i] = abs(nums1[i] - nums2[i]);
            maxDiff = max(maxDiff, diffs[i]);
        }

        if (maxDiff == 0) return 0;

        vector<long long> freq(maxDiff + 1, 0);
        for (int d : diffs) {
            freq[d]++;
        }

        for (int d = maxDiff; d >= 1 && k > 0; --d) {
            long long count = freq[d];
            if (count == 0) continue;

            if (k >= count) {
                k -= count;
                freq[d - 1] += count;
                freq[d] = 0;
            } else {
                freq[d] -= k;
                freq[d - 1] += k;
                k = 0;
            }
        }

        long long ans = 0;
        for (long long d = 1; d <= maxDiff; ++d) {
            if (freq[d] > 0) {
                ans += freq[d] * d * d;
            }
        }
        return ans;
    }
};