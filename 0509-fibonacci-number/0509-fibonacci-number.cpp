class Solution {
public:
    int fib(int n) {
       long long sum = 0;
       long long a=1,b=1;
       if(n==0) return 0;
       if(n == 1 || n == 2) return 1;
        while(n>2){
            sum = a+b;
            a= b;
            b = sum;
            n--;
        
       }
       return sum;
    }
};