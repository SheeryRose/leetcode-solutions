class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> degree;  // out - in

        for (auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            degree[p[0]]++;
            degree[p[1]]--;
        }

        int start = pairs[0][0];
        for (auto& [node, d] : degree) {
            if (d == 1) {
                start = node;
                break;
            }
        }

        vector<vector<int>> path;
        vector<int> nodeStack;
        nodeStack.push_back(start);

        // Hierholzer: when a node has no unused edge left, record the edge that led to it
        vector<int> edgeFrom;  // parallel stack: the node we came from
        edgeFrom.push_back(-1);

        while (!nodeStack.empty()) {
            int u = nodeStack.back();
            if (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                nodeStack.push_back(v);
                edgeFrom.push_back(u);
            } else {
                int from = edgeFrom.back();
                nodeStack.pop_back();
                edgeFrom.pop_back();
                if (from != -1) path.push_back({from, u});
            }
        }

        reverse(path.begin(), path.end());
        return path;
    }
};