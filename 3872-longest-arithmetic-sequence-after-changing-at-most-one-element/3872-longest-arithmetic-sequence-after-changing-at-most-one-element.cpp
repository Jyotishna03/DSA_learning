class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) return n;

        vector<int> left(n, 1), right(n, 1);
        left[0] = 1;
        left[1] = 2;
        for (int i = 2; i < n; ++i) {
            long long d1 = static_cast<long long>(nums[i]) - nums[i - 1];
            long long d0 = static_cast<long long>(nums[i - 1]) - nums[i - 2];
            left[i] = (d1 == d0) ? left[i - 1] + 1 : 2;
        }

        right[n - 1] = 1;
        right[n - 2] = 2;
        for (int i = n - 3; i >= 0; --i) {
            long long d1 = static_cast<long long>(nums[i + 1]) - nums[i];
            long long d2 = static_cast<long long>(nums[i + 2]) - nums[i + 1];
            right[i] = (d1 == d2) ? right[i + 1] + 1 : 2;
        }

        int ans = 2;
        for (int i = 0; i < n; ++i) {
            ans = max({ans, left[i], right[i]});
            if (i > 0) ans = max(ans, left[i - 1] + 1);
            if (i + 1 < n) ans = max(ans, right[i + 1] + 1);
        }

        for (int i = 1; i + 1 < n; ++i) {
            long long gap = static_cast<long long>(nums[i + 1]) - nums[i - 1];
            if (gap % 2 != 0) continue;

            long long d = gap / 2;
            int l_len = 1;
            if (i - 2 >= 0 && static_cast<long long>(nums[i - 1]) - nums[i - 2] == d) {
                l_len = left[i - 1];
            }

            int r_len = 1;
            if (i + 2 < n && static_cast<long long>(nums[i + 2]) - nums[i + 1] == d) {
                r_len = right[i + 1];
            }

            // l_len elements ending at i-1 + 1 replaced element at i + r_len elements starting at i+1
            ans = max(ans, l_len + 1 + r_len);
        }

        return ans;
    }
};