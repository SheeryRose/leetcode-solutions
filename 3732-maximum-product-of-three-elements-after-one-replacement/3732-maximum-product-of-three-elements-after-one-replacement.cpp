class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long m1 = 0, m2 = 0;  // two largest absolute values
        for (int x : nums) {
            long long v = llabs((long long)x);
            if (v > m1) {
                m2 = m1;
                m1 = v;
            } else if (v > m2) {
                m2 = v;
            }
        }
        return m1 * m2 * 100000LL;
    }
};