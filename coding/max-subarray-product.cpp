class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int maxproduct = nums[0];
        int minproduct = nums[0];
        int ansproduct = nums[0];
        // The logic is different for max product subarray when encountering negative integers.
        // Whenever you encounter a negative number - the minimum product till now should be used as after multiplication -> it will be maximum
        // -2 * -3 -> 6
        // 3  * -3 ->  -9
        // Do a dry run and see ^-^
        for(int i = 1; i < nums.size(); i++)
        {
            if(nums[i] < 0)
            swap(maxproduct, minproduct);

            maxproduct = max(nums[i], maxproduct*nums[i]);
            minproduct = min(nums[i], minproduct*nums[i]);

            ansproduct = max(ansproduct, maxproduct);
        }
        return ansproduct;
    }
};
