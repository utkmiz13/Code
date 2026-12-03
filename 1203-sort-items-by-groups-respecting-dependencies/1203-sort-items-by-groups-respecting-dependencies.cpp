
class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign unique groups to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        int totalGroups = m;

        // Create graphs
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(totalGroups);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(totalGroups, 0);

        // Build dependency graphs
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                if (group[prev] == group[i]) {
                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;
                }
                else {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort function
        auto topoSort = [](vector<vector<int>>& graph,
                           vector<int>& indegree) {

            vector<int> result;
            queue<int> q;

            for (int i = 0; i < indegree.size(); i++) {
                if (indegree[i] == 0)
                    q.push(i);
            }

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                result.push_back(u);

                for (int v : graph[u]) {
                    indegree[v]--;

                    if (indegree[v] == 0)
                        q.push(v);
                }
            }

            if (result.size() != graph.size())
                return vector<int>();

            return result;
        };

        // Sort groups
        vector<int> sortedGroups =
            topoSort(groupGraph, groupIndegree);

        if (sortedGroups.empty() && totalGroups > 0)
            return {};

        // Sort items
        vector<int> sortedItems =
            topoSort(itemGraph, itemIndegree);

        if (sortedItems.size() != n)
            return {};

        // Group items together
        vector<vector<int>> groupedItems(totalGroups);

        for (int item : sortedItems) {
            groupedItems[group[item]].push_back(item);
        }

        // Build final answer
        vector<int> answer;

        for (int g : sortedGroups) {
            for (int item : groupedItems[g]) {
                answer.push_back(item);
            }
        }

        return answer;
    }
};
