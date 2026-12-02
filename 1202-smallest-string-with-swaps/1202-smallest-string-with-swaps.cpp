
class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        // Step 1: Connect indices that can be swapped
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Step 2: Group characters by connected component
        vector<vector<int>> groups(n);

        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(i);
        }

        // Step 3: Sort characters in each group
        for (int i = 0; i < n; i++) {
            if (groups[i].empty()) continue;

            string chars = "";

            for (int idx : groups[i])
                chars += s[idx];

            sort(chars.begin(), chars.end());

            sort(groups[i].begin(), groups[i].end());

            // Step 4: Place smallest characters at smallest indices
            for (int j = 0; j < groups[i].size(); j++) {
                s[groups[i][j]] = chars[j];
            }
        }

        return s;
    }
};
