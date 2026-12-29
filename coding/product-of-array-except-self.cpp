class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        vector<int> pr;
        vector<int> su;
        int len = nums.size();
        pr.resize(len);
        su.resize(len);

        // Construct prefix and suffix product arrays
        // Multiply the left in prefix and right in suffix arrays for answer
        // If its towards the extreme ends - 1*left or 1*right

        for(int i = 0; i < len; i++)
        {
            pr[i] = nums[i];
            if(i>0)
            pr[i] *= pr[i-1];
        }

        for(int i = len-1; i >= 0; i--)
        {
            su[i] = nums[i];
            if(i < (len-1))
            su[i] *= su[i+1];
        }

        vector<int> ans;
        ans.resize(len, 1);

        for(int i = 0; i < len; i++)
        {
            if(i > 0)
            ans[i] *= pr[i-1];

            if(i < (len-1))
            ans[i] *= su[i+1];
        }

        return ans;
    }
};
