
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> pre(n, 2), suf(n, 2);
        vector<int> d(n, 0);

        for (int i = 1; i < n; i++) {
            d[i] = nums[i] - nums[i - 1];
        }

        pre[0] = 1;
        int ans = 1;

        // Prefix
        for (int i = 1; i < n; i++) {
            if (i > 1 && d[i] == d[i - 1])
                pre[i] = pre[i - 1] + 1;

            ans = max(ans, pre[i]);
        }

        if (ans == n) return n;

        ans++;

        // Suffix
        suf[n - 1] = 1;

        for (int i = n - 2; i >= 0; i--) {
            if (i < n - 2 && d[i + 1] == d[i + 2])
                suf[i] = suf[i + 1] + 1;
        }

        // Try changing every element
        for (int i = 0; i < n; i++) {

            if (i > 0)
                ans = max(ans, pre[i - 1] + 1);

            if (i + 1 < n)
                ans = max(ans, suf[i + 1] + 1);

            if (i > 0 && i < n - 1) {
                int diff = nums[i + 1] - nums[i - 1];

                if (diff % 2 == 0) {
                    diff /= 2;

                    int k = 3;

                    if (i > 1 && diff == d[i - 1])
                        k += pre[i - 1] - 1;

                    if (i < n - 2 && diff == d[i + 2])
                        k += suf[i + 1] - 1;

                    ans = max(ans, k);
                }
            }
        }

        return ans;
    }
};
