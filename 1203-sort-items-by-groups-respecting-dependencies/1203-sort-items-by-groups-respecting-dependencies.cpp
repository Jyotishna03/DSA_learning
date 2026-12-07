class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int nextGroup = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = nextGroup++;
            }
        }

        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<unordered_set<int>> groupAdjSet(nextGroup);
        vector<int> groupIndegree(nextGroup, 0);

        for (int curr = 0; curr < n; ++curr) {
            for (int prev : beforeItems[curr]) {
                // Item dependency: prev must come before curr
                itemAdj[prev].push_back(curr);
                itemIndegree[curr]++;

                // Group dependency: if different groups, group[prev] must precede group[curr]
                int gPrev = group[prev];
                int gCurr = group[curr];
                if (gPrev != gCurr && groupAdjSet[gPrev].insert(gCurr).second) {
                    groupIndegree[gCurr]++;
                }
            }
        }

        auto topoSort = [](int totalNodes, const auto& adj, vector<int> indegree) -> vector<int> {
            queue<int> q;
            for (int i = 0; i < totalNodes; ++i) {
                if (indegree[i] == 0) {
                    q.push(i);
                }
            }

            vector<int> order;
            order.reserve(totalNodes);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                order.push_back(u);

                for (int v : adj[u]) {
                    if (--indegree[v] == 0) {
                        q.push(v);
                    }
                }
            }
            return (static_cast<int>(order.size()) == totalNodes) ? order : vector<int>{};
        };

        vector<int> groupOrder = topoSort(nextGroup, groupAdjSet, groupIndegree);
        if (groupOrder.empty()) return {};

        vector<int> itemOrder = topoSort(n, itemAdj, itemIndegree);
        if (itemOrder.empty()) return {};

        vector<vector<int>> itemsInGroup(nextGroup);
        for (int item : itemOrder) {
            itemsInGroup[group[item]].push_back(item);
        }

        vector<int> result;
        result.reserve(n);
        for (int g : groupOrder) {
            for (int item : itemsInGroup[g]) {
                result.push_back(item);
            }
        }
        return result;
    }
};