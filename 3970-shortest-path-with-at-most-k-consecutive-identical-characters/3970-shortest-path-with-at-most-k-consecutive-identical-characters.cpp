class Solution {
public:
    int shortestPath(int n, vector<vector<int>>& edges, string labels, int k) {
        vector<vector<pair<int, int>>> adj(n);
        for (auto& e : edges) adj[e[0]].push_back({e[1], e[2]});

        const long long INF = LLONG_MAX;
        vector<long long> dist((long long)n * k, INF);

        // state index = node * k + (run - 1)
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
        dist[0] = 0;
        pq.push({0, 0});

        while (!pq.empty()) {
            auto [d, state] = pq.top();
            pq.pop();
            if (d > dist[state]) continue;

            int u = state / k;
            int run = state % k + 1;

            for (auto& [v, w] : adj[u]) {
                int nr = (labels[v] == labels[u]) ? run + 1 : 1;
                if (nr > k) continue;
                int ns = v * k + (nr - 1);
                if (d + w < dist[ns]) {
                    dist[ns] = d + w;
                    pq.push({dist[ns], ns});
                }
            }
        }

        long long ans = INF;
        for (int r = 0; r < k; r++) ans = min(ans, dist[(long long)(n - 1) * k + r]);
        return ans == INF ? -1 : (int)ans;
    }
};