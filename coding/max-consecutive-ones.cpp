class Solution {
public:
    int findMaxConsecutiveOnes(vector<int>& nums) {
        int maxOnes = 0;
        int localmaxOnes = 0;
        //Traverse the array, update local maxima with +1 each time 1 is encountered,
        //Incase 0 is encountered -> Update maxOnes i.e global maxima with max(local, global) and set local maxima to 0 & go on
        for(auto num: nums)
        {
            if(num == 1)
            {
                localmaxOnes++;
            }
            else
            {
                maxOnes = max(localmaxOnes, maxOnes);
                localmaxOnes = 0;
            }
        }

        maxOnes = max(localmaxOnes, maxOnes);
        return maxOnes;
    }
};
