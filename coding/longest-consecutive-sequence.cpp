// Actual solution way below. The expected runtime complexity is O(n) ((using set)) not O(nlogn) ((which is by sorting))
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        int maxG = 0;
        int maxL = (nums.size()?1:0);

        sort(nums.begin(), nums.end());

        for(int i = 1; i < nums.size(); i++)
        {
            if(nums[i-1] == nums[i])
            {
                continue;
            }
            if((nums[i-1] + 1) == (nums[i]))
            {
                maxL++;
            }
            else
            {
                maxG = max(maxL, maxG);
                maxL = 1;
            }
        }
        return max(maxG, maxL);
    }
};


class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        //Take a unordered set or a hash set, insert the elements from the input as-is
        //Have a loop and check for all the elements. NOT from the array - as it will have duplicates.

        //If the element-1 is in set - don't do anything.
        //If the element-1 is not in set -> it might be the starting point for a long subsequence
        //-----> From element i.e the currentElement = element check for all currentElement+1, currentElement+2 etc until not found in set -> Use a loop, update curr element and KEEP UPDATING THE CURRENT/LOCAL STREAK.
        //Once done with the loop -> update the global streak with max(local, global) i.e Kadane's algorithm!
        //Return longest streak i.e global streak at the very end

        unordered_set<int> s(nums.begin(), nums.end());
        int globalStreak = 0;

        for(int num: s)
        {
            if(s.find(num-1) == s.end()) //NOT FOUND IN SET
            {
                int currentElement = num;
                int localStreak = 1; //With the current element as the starting element for the streak

                while(s.find(currentElement+1) != s.end()) //IF FOUND IN SET
                {
                    currentElement++; //update the current element by incrementing by 1 for continuation of the streak
                    localStreak++;
                }

                globalStreak = max(localStreak, globalStreak); //KADANE IT
            }
        }

        return globalStreak;
    
    }
};
