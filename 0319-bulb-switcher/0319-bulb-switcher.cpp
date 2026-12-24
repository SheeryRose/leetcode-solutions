
class Solution {
public:
    int bulbSwitch(int n) {
        long long r = (long long)sqrt((double)n);
        // fix any floating-point rounding error
        while (r * r > n) r--;
        while ((r + 1) * (r + 1) <= n) r++;
        return (int)r;
    }
};