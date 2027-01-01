class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int maxSum = nums[0];
        int localSum = nums[0];

        for(int i = 1; i < nums.size(); i++)
        {
            if((localSum+nums[i]) > nums[i])
            localSum += nums[i];
            else
            {
                localSum = nums[i];
            }
            maxSum = max(localSum, maxSum);
        }

        return maxSum;
    }
};
