class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int n = nums.size();
        int greaterel = nums[0];
        int greatercount = 0;
        for(int num: nums)
        {
            if(num == greaterel)
            greatercount++;
            else
            {
                greatercount--;

                if(greatercount == 0)
                {
                    greaterel = num;
                    greatercount = 1;
                }
            }
        }

        greatercount = 0;

        for(int num: nums)
        {
            if(num == greaterel)
            greatercount++;
        }

        if(greatercount >= (n/2))
        return greaterel;
        else
        return -1;
    }
};
