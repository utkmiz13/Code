
class Solution {
public:
    map<tuple<int, int, int>, bool> dp;

    bool solve(string &s1, string &s2, int i, int j, int diff) {

        if (i == s1.size() && j == s2.size())
            return diff == 0;

        auto state = make_tuple(i, j, diff);

        if (dp.count(state))
            return dp[state];

        bool ans = false;

        // Numbers in s1
        int num = 0;
        for (int k = i; k < s1.size() && k < i + 3; k++) {
            if (!isdigit(s1[k])) break;

            num = num * 10 + (s1[k] - '0');

            if (solve(s1, s2, k + 1, j, diff + num))
                return dp[state] = true;
        }

        // Numbers in s2
        num = 0;
        for (int k = j; k < s2.size() && k < j + 3; k++) {
            if (!isdigit(s2[k])) break;

            num = num * 10 + (s2[k] - '0');

            if (solve(s1, s2, i, k + 1, diff - num))
                return dp[state] = true;
        }

        // s1 has extra characters, consume from s2
        if (diff > 0 && j < s2.size() && isalpha(s2[j])) {
            if (solve(s1, s2, i, j + 1, diff - 1))
                return dp[state] = true;
        }

        // s2 has extra characters, consume from s1
        if (diff < 0 && i < s1.size() && isalpha(s1[i])) {
            if (solve(s1, s2, i + 1, j, diff + 1))
                return dp[state] = true;
        }

        // Match equal characters
        if (diff == 0 && i < s1.size() && j < s2.size()
            && isalpha(s1[i]) && isalpha(s2[j])
            && s1[i] == s2[j]) {

            if (solve(s1, s2, i + 1, j + 1, 0))
                return dp[state] = true;
        }

        return dp[state] = false;
    }

    bool possiblyEquals(string s1, string s2) {
        dp.clear();
        return solve(s1, s2, 0, 0, 0);
    }
};
