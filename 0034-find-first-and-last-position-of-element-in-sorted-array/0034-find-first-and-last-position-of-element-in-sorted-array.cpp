class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        return {findFirst(nums,target), findLast(nums,target)};
    }
        
        private: 
        int findFirst(vector<int>& nums,int target){
            int firstIdx = -1;
            int lo = 0;
            int hi = nums.size()-1;
        
            while(lo<=hi){
            int mid = lo + (hi-lo)/2;
            if(nums[mid]==target){
                if(mid == 0 || nums[mid-1]!=target){
                   firstIdx=mid;
                   break;
                   
                }
                else{
                    hi = mid-1;
                }   
            }
           else if(nums[mid]<target) lo=mid+1;
           else hi=mid-1;
        }
        return firstIdx;
        }
        
        private: 
        int findLast(vector<int>& nums,int target){
            int LastIdx = -1;
            int lo = 0;
            int hi = nums.size()-1;
         
            while(lo<=hi){
            int mid = lo + (hi-lo)/2;
            if(nums[mid]==target){
                if(mid == nums.size() -1|| nums[mid+1]!=target){
                  LastIdx=mid;
                  break;
                
                }
                else{
                    lo=mid+1;
                }   
            }
           else if(nums[mid]<target) lo=mid+1;
           else hi=mid-1;
        }
        return LastIdx;
        }
    };
