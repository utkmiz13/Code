
class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        int N = 1 << n;

        vector<int> prereq(n, 0);

        
        for (auto &e : edges) {
            int u = e[0], v = e[1];
            prereq[v] |= (1 << u);
        }

        vector<long long> dp(N, LLONG_MIN);

        dp[0] = 0;

        for (int mask = 0; mask < N; mask++) {

            if (dp[mask] == LLONG_MIN)
                continue;

            int pos = __builtin_popcount(mask) + 1;

            for (int v = 0; v < n; v++) {

                
                if (mask & (1 << v))
                    continue;

                
                if ((prereq[v] & mask) != prereq[v])
                    continue;

                int newMask = mask | (1 << v);

                long long profit = dp[mask] + 
                                   1LL * score[v] * pos;

                dp[newMask] = max(dp[newMask], profit);
            }
        }

        return dp[N - 1];
    }
};
