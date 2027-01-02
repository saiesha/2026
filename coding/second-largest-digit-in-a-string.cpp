class Solution {
public:
    int secondHighest(string s) {
        int highest = -1;
        int secondhighest = -1;

        for(auto ch: s)
        {
            if(ch >= '0' && ch <= '9')
            {
                int val = ch - '0';

                if(val > highest)
                {
                    secondhighest = highest;
                    highest = val;
                }
                else if(val > secondhighest && (highest != val))
                {
                    secondhighest = val;
                }
            }
        }

        return secondhighest;
    }
};
