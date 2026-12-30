class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        unordered_map<string, int> mp;
        int i = 1;

        for(auto str: arr)
        {
            mp[str]++;
        }

        for(auto str: arr)
        {
            if(mp[str] == 1)
            {
                if(i == k)
                return str;

                i++;
            }
        }

        return "";
    }
};
