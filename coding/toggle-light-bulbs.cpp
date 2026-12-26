class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<int> ans;
        unordered_map<int, int> mp;

        for(auto i: bulbs)
        {
            mp[i]++;
        }

        for(auto i: mp)
        {
            if((i.second)%2 != 0)
            ans.push_back(i.first);
        }
        sort(ans.begin(), ans.end());
        return ans;
    }
};
