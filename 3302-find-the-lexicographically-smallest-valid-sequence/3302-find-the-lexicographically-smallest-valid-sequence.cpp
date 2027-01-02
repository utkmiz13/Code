
class Solution {
public:
    vector<int> validSequence(string word1, string word2) {
        int n = word1.size();
        int m = word2.size();

        vector<int> suf0(n + 1, 0);
        vector<int> suf1(n + 1, 0);

        int exact = 0;
        int one = 0;

        // Precompute suffix matching
        for (int i = n - 1; i >= 0; i--) {
            int old0 = exact;
            int old1 = one;

            // Match without any mismatch
            if (old0 < m &&
                word1[i] == word2[m - 1 - old0]) {
                exact = old0 + 1;
            }

            // Match using at most one mismatch
            if (old1 < m &&
                word1[i] == word2[m - 1 - old1]) {
                one = max(one, old1 + 1);
            }

            // Use mismatch from the exact state
            if (old0 < m &&
                word1[i] != word2[m - 1 - old0]) {
                one = max(one, old0 + 1);
            }

            suf0[i] = exact;
            suf1[i] = one;
        }

        vector<int> ans;
        int j = 0;
        bool used = false;

        // Greedy selection
        for (int i = 0; i < n && j < m; i++) {
            int remaining = m - j - 1;

            if (word1[i] == word2[j]) {
                if ((used && suf0[i + 1] >= remaining) ||
                    (!used && suf1[i + 1] >= remaining)) {

                    ans.push_back(i);
                    j++;
                }
            }
            else if (!used && suf0[i + 1] >= remaining) {
                ans.push_back(i);
                j++;
                used = true;
            }
        }

        if (j == m) return ans;

        return {};
    }
};
