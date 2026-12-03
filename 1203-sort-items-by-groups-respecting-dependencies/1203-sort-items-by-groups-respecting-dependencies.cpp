class Solution {
    vector<int> topoSort(vector<vector<int>>& graph, vector<int>& indeg, vector<int>& nodes) {
        queue<int> q;
        for (int v : nodes)
            if (indeg[v] == 0) q.push(v);
        vector<int> order;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (int v : graph[u])
                if (--indeg[v] == 0) q.push(v);
        }
        if (order.size() != nodes.size()) return {};
        return order;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // give every ungrouped item its own new group
        for (int i = 0; i < n; i++)
            if (group[i] == -1) group[i] = m++;

        vector<vector<int>> itemGraph(n), groupGraph(m);
        vector<int> itemIndeg(n, 0), groupIndeg(m, 0);

        for (int i = 0; i < n; i++) {
            for (int b : beforeItems[i]) {
                itemGraph[b].push_back(i);
                itemIndeg[i]++;
                if (group[b] != group[i]) {
                    groupGraph[group[b]].push_back(group[i]);
                    groupIndeg[group[i]]++;
                }
            }
        }

        vector<int> allItems(n), allGroups(m);
        iota(allItems.begin(), allItems.end(), 0);
        iota(allGroups.begin(), allGroups.end(), 0);

        vector<int> itemOrder = topoSort(itemGraph, itemIndeg, allItems);
        vector<int> groupOrder = topoSort(groupGraph, groupIndeg, allGroups);
        if (itemOrder.empty() || groupOrder.empty()) return {};

        // items in global topological order, bucketed by group
        vector<vector<int>> byGroup(m);
        for (int it : itemOrder) byGroup[group[it]].push_back(it);

        vector<int> result;
        for (int g : groupOrder)
            for (int it : byGroup[g]) result.push_back(it);
        return result;
    }
};