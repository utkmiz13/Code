
class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        long long ans = 0;

        // Contribution as maximum
        for (int i = 0; i < n; i++) {
            long long left = i + 1;
            long long right = n - i;

            for (int j = i + 1; j < n; j++) {
                if (nums[j] > nums[i]) {
                    right = j - i;
                    break;
                }
            }

            for (int j = i - 1; j >= 0; j--) {
                if (nums[j] >= nums[i]) {
                    left = i - j;
                    break;
                }
            }

            ans += 1LL * nums[i] * left * right;
        }

        // Contribution as minimum
        for (int i = 0; i < n; i++) {
            long long left = i + 1;
            long long right = n - i;

            for (int j = i + 1; j < n; j++) {
                if (nums[j] < nums[i]) {
                    right = j - i;
                    break;
                }
            }

            for (int j = i - 1; j >= 0; j--) {
                if (nums[j] <= nums[i]) {
                    left = i - j;
                    break;
                }
            }

            ans -= 1LL * nums[i] * left * right;
        }

        return ans;
    }
};
