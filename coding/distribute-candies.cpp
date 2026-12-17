//https://leetcode.com/problems/distribute-candies
class Solution {
public:
    int distributeCandies(vector<int>& candyType) {
        unordered_set<int> s;

        for(auto c: candyType)
        {
            s.insert(c);
        }

        return ((candyType.size()/2)>=(s.size()))?(s.size()):(candyType.size())/2;
    }
};
