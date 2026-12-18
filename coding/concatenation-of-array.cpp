class Solution {
public:
    vector<int> getConcatenation(vector<int>& nums) {
        vector<int> ans = nums;

        for(int i = 0; i < nums.size(); i++)
        {
            ans.push_back(nums[i]);
        }

        return ans;
    }
};

/*
class Solution {
public:
    vector<int> getConcatenation(vector<int>& nums) {
        vector<int> ans;
        int n = nums.size();
        ans.resize(2*n);

        for(int i = 0; i < n; i++)
        {
            ans[i] = nums[i];
            ans[i+n] = nums[i];
        }

        return ans;
    }
};
*/
