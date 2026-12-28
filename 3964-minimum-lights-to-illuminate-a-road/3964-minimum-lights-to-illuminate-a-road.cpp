class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 2, 0);

        for (int i = 0; i < n; i++) {
            int v = lights[i];
            if (v > 0) {
                int l = max(0, i - v);
                int r = min(n - 1, i + v);
                diff[l]++;
                diff[r + 1]--;
            }
        }

        vector<bool> lit(n, false);
        int run = 0;
        for (int i = 0; i < n; i++) {
            run += diff[i];
            lit[i] = run > 0;
        }

        int count = 0;
        int i = 0;
        while (i < n) {
            if (lit[i]) {
                i++;
            } else {
                count++;
                i += 3;  // a new bulb at i+1 covers i, i+1, i+2
            }
        }
        return count;
    }
};