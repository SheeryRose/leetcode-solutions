class Solution {
    vector<int> parent;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];   // path halving
            x = parent[x];
        }
        return x;
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);

        vector<bool> result;
        for (auto &req : requests) {
            int pu = find(req[0]), pv = find(req[1]);

            if (pu == pv) {
                result.push_back(true);
                continue;
            }

            bool ok = true;
            for (auto &r : restrictions) {
                int px = find(r[0]), py = find(r[1]);
                if ((px == pu && py == pv) || (px == pv && py == pu)) {
                    ok = false;
                    break;
                }
            }

            if (ok) parent[pu] = pv;
            result.push_back(ok);
        }
        return result;
    }
};