class Solution {
public:
    int removeElement(vector<int>& nums, int val) {
        int count = 0;

        for(int i = 0; i < nums.size(); i++)
        {
            if(nums[i] != val)
            {
                nums[count++] = nums[i];
            }
        }
        //Increment one pointer for traversing, another to keep track of the elements modified/not equal to the provided value
        return count;
    }
};
