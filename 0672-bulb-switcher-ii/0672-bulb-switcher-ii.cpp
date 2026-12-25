class Solution {
public:
    int flipLights(int n, int presses) {
        int m = min(n, 6);
        set<vector<int>> states;

        for (int mask = 0; mask < 16; mask++) {
            int c = __builtin_popcount(mask);
            if (c > presses || (presses - c) % 2 != 0) continue;

            vector<int> bulbs(m, 1);  // 1 = on
            for (int i = 0; i < m; i++) {
                int label = i + 1;
                if ((mask & 1))                     bulbs[i] ^= 1;               // button 1: all
                if ((mask & 2) && label % 2 == 0)   bulbs[i] ^= 1;               // button 2: even
                if ((mask & 4) && label % 2 == 1)   bulbs[i] ^= 1;               // button 3: odd
                if ((mask & 8) && label % 3 == 1)   bulbs[i] ^= 1;               // button 4: 3k+1
            }
            states.insert(bulbs);
        }
        return (int)states.size();
    }
};