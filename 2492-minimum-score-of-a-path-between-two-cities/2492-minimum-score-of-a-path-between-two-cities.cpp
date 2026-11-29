
class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    void unite(int x, int y) {
        x = find(x);
        y = find(y);

        if (x == y) return;

        if (sz[x] < sz[y])
            swap(x, y);

        parent[y] = x;
        sz[x] += sz[y];
    }

    int minScore(int n, vector<vector<int>>& roads) {
        parent.resize(n + 1);
        sz.assign(n + 1, 1);

        for (int i = 1; i <= n; i++)
            parent[i] = i;

        // Build connected components
        for (auto& road : roads) {
            unite(road[0], road[1]);
        }

        int root = find(1);
        int ans = INT_MAX;

        // Find minimum edge in city 1's component
        for (auto& road : roads) {
            if (find(road[0]) == root) {
                ans = min(ans, road[2]);
            }
        }

        return ans;
    }
};
