class Solution {
public:
    bool isPalindrome(int x) {
    long long s=0,r;
    int c = x;
    if(x<0) return false;
    while (x>0)
    {
        r=x%10;
        s=r+(s*10);
        x=x/10;
    }
     return s==c;
    
    }
   
};