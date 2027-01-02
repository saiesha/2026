class Solution {
public:
    void sortZeroOneTwo(vector<int>& nums) {
        int low = 0;
        int high = nums.size()-1;
        int mid = 0;

        while((low <= mid)&&(mid<=high))
        {
            if(nums[mid] == 1)
            {
                mid++;
            }
            else if(nums[mid] == 0)
            {
                swap(nums[low], nums[mid]);
                low++;
                mid++;
            }
            else if(nums[mid] == 2)
            {
                swap(nums[mid], nums[high]);
                high--;
            }
        }
    }
};
