class Solution {
public:
    void rotatePart(int i,int j,vector<int>& nums){
        while(i<=j){
            int temp = nums[i];
            nums[i] = nums[j];
            nums[j] = temp;
            i++;
            j--;
        }
    }
    void rotate(vector<int>& nums, int k) {
        int n = nums.size();
        
        k = k % n;
        rotatePart(0,n-k-1,nums);
        rotatePart(n-k,n-1,nums);
        rotatePart(0,n-1,nums);

    }
};