
class Solution {
public:
    bool solve(vector<int>& nums, vector<int>& bucket,
               int index, int target, int k) {

        if (index == nums.size())
            return true;

        for (int i = 0; i < k; i++) {

            if (bucket[i] + nums[index] > target)
                continue;

            // Skip identical bucket states
            if (i > 0 && bucket[i] == bucket[i - 1])
                continue;

            bucket[i] += nums[index];

            if (solve(nums, bucket, index + 1, target, k))
                return true;

            bucket[i] -= nums[index];

            // No need to try other empty buckets
            if (bucket[i] == 0)
                break;
        }

        return false;
    }

    bool canPartitionKSubsets(vector<int>& nums, int k) {

        int sum = accumulate(nums.begin(), nums.end(), 0);

        if (sum % k != 0)
            return false;

        int target = sum / k;

        sort(nums.rbegin(), nums.rend());

        if (nums[0] > target)
            return false;

        vector<int> bucket(k, 0);

        return solve(nums, bucket, 0, target, k);
    }
};
