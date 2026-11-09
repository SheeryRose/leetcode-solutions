class Solution {
public:
    vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) {
        int n = arrival.size();
        set<int> freeSet;
        for (int i = 0; i < k; i++) freeSet.insert(i);

        // (finishTime, serverId)
        priority_queue<pair<long long,int>,
                       vector<pair<long long,int>>, greater<>> busy;

        vector<int> cnt(k, 0);

        for (int i = 0; i < n; i++) {
            long long t = arrival[i];

            // release servers that have finished by time t
            while (!busy.empty() && busy.top().first <= t) {
                freeSet.insert(busy.top().second);
                busy.pop();
            }

            if (freeSet.empty()) continue;   // dropped

            auto it = freeSet.lower_bound(i % k);
            if (it == freeSet.end()) it = freeSet.begin();   // wrap around

            int id = *it;
            freeSet.erase(it);
            cnt[id]++;
            busy.push({t + load[i], id});
        }

        int mx = *max_element(cnt.begin(), cnt.end());
        vector<int> ans;
        for (int i = 0; i < k; i++)
            if (cnt[i] == mx) ans.push_back(i);
        return ans;
    }
};