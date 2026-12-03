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

        // Graphs and indegrees
        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupGraph(m);
        vector<int> groupIndegree(m, 0);

        // Build both graphs
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                if (group[prev] == group[i]) {
                    // Same group: item dependency
                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;
                }
                else {
                    // Different groups: group dependency
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort for items
        auto topoSort = [](vector<vector<int>>& graph,
                           vector<int>& indegree,
                           int size) {

            vector<int> order;
            queue<int> q;

            for (int i = 0; i < size; i++) {
                if (indegree[i] == 0) {
                    q.push(i);
                }
            }

            while (!q.empty()) {
                int node = q.front();
                q.pop();

                order.push_back(node);

                for (int neighbor : graph[node]) {
                    indegree[neighbor]--;

                    if (indegree[neighbor] == 0) {
                        q.push(neighbor);
                    }
                }
            }

            if (order.size() != size) {
                return vector<int>();
            }

            return order;
        };

        // Sort groups
        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree, m);

        if (groupOrder.empty() && m > 0) {
            return {};
        }

        // Sort items
        vector<int> itemOrder =
            topoSort(itemGraph, itemIndegree, n);

        if (itemOrder.empty()) {
            return {};
        }

        // Collect items belonging to each group
        vector<vector<int>> groupedItems(m);

        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        // Construct final answer using group order
        vector<int> result;

        for (int grp : groupOrder) {
            for (int item : groupedItems[grp]) {
                result.push_back(item);
            }
        }

        return result;
    }
};