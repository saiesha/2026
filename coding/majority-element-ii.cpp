class Solution {
public:
    vector<int> majorityElementTwo(vector<int>& nums) {
        int first = 0;
        int second = 0;
        int fc = 0;
        int sc = 0;

        int n = nums.size();

        vector<int> ans;
        
        // Initialise first, second
        // Check for equality with current number
        // Decrement if not matching

        // But order will be -> Match first -> match second -> Change first -> Change second -> Decrement with all if else if structure
        for(int num: nums)
        {
            if(first == num)
            fc++;
            else if(second == num)
            sc++;
            else if(fc == 0)
            {
                first = num;
                fc = 1;
            }
            else if(sc == 0)
            {
                second = num;
                sc = 1;
            }
            else
            {
                fc--;
                sc--;
            }
        }

        //Verification of counts:
        fc = 0;
        sc = 0;

        for(int num: nums)
        {
            if(first == num)
            fc++;
            else if(second == num)
            sc++;
        }

        if(fc > (n/3))
        ans.push_back(first);

        if(sc > (n/3))
        ans.push_back(second);

        return ans;
    }
};
