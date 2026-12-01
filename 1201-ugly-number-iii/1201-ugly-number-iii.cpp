class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long A = a, B = b, C = c;
        long long ab = lcm(A, B);
        long long ac = lcm(A, C);
        long long bc = lcm(B, C);
        long long abc = lcm(ab, C);

        long long lo = 1, hi = 2000000000LL;
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            long long cnt = mid / A + mid / B + mid / C
                          - mid / ab - mid / ac - mid / bc
                          + mid / abc;
            if (cnt >= n) hi = mid;
            else lo = mid + 1;
        }
        return (int)lo;
    }
};
