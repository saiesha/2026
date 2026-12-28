class Solution {
public:
    int pivotIndex(vector<int>& nums) {
        vector<int> pr;
        vector<int> su;

        pr.resize(nums.size(), 0);
        su.resize(nums.size(), 0);

        for(int i = 0; i < nums.size(); i++)
        {
            pr[i] = nums[i];

            if(i>0)
            pr[i] += pr[i-1];
        }

        for(int i = nums.size()-1; i >= 0; i--)
        {
            su[i] = nums[i];
            if(i != (nums.size()-1))
            su[i] += su[i+1];
        }

        for(int i = 0; i < nums.size(); i++)
        {
            if(pr[i] == su[i])
            return i;
        }

        return -1;
    }
};
