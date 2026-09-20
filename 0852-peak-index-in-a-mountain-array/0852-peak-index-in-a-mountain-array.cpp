class Solution {
public:
    int peakIndexInMountainArray(vector<int>& arr) {
        // 1 3 5 4 3 2 1 0
        int n = arr.size();
        int idx = -1;
        for(int i=1;i<=n-2;i++){
            if(arr[i]>arr[i-1] && arr[i]>arr[i+1]){
                idx = i;
                break;
            }
        }
        return idx;
    }
};