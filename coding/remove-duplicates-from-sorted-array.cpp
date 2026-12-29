class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int TBC = 1;
        // Start with a index which needs to be changed TBC = 1 as the first element is always starting as unique till its traversed i.e no need to change index 0.
        // Also TBC will give the number of elements that are unique and considered as answer. Therefore, return TBC as answer

        // Traverse the array - incase of duplicity with the previous number - carry on; else, update TBC with new number (by i) and then, increment TBC for the next index.

        // i collects all non-duplicate values/indices whereas TBC is used for updating duplicate values which will anyway be incremented one by one
        for(int i = 1; i < nums.size(); i++)
        {
            if(nums[i-1] != nums[i])
            {
                nums[TBC++] = nums[i];
            }
        }

        return TBC;
    }
};
