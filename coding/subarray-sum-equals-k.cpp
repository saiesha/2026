class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        int sum = 0;
        int count = 0;
        unordered_map<int, int> mp;

        // The subarray with 0 elements = 1 so mark mp[0] = 1 for default value
        // Use a variable to calculate running sum
        // Count the frequency of sum-k (i.e the difference, also sum > k after sometime so make sure sum-k is written not k-sum)
        // If theres no matching one -> its default value is 0 else, the frequency
        // Add the sum into the hash map
        mp[0] = 1;
        for(int i = 0; i < nums.size(); i++)
        {
            sum += nums[i];
            count += mp[sum-k];
            mp[sum]++;
        }

        return count;
    }
};
