class Solution {
public:
    int numOfSubarrays(vector<int>& arr) {
        const int MOD = 1'000'000'007;
        long long even = 1, odd = 0;   // counts of prefix parities seen so far (empty prefix is even)
        int parity = 0;
        long long ans = 0;

        for (int x : arr) {
            parity ^= (x & 1);
            if (parity) {
                ans += even;   // odd prefix pairs with an earlier even prefix
                odd++;
            } else {
                ans += odd;    // even prefix pairs with an earlier odd prefix
                even++;
            }
            ans %= MOD;
        }
        return (int)ans;
    }
};