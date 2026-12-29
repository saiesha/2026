class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
       vector<vector<int>> buckets;
       int n = nums.size();
       buckets.resize(n+1);
       unordered_map<int, int> mp;

       vector<int> ans;

       for(int num: nums)
       {
            mp[num]++;
       }

       for(auto it: mp)
       {
            buckets[it.second].push_back(it.first);
       }

       for(int i = n; i >= 0; i--)
       {
            for(auto bucket: buckets[i])
            {
                if(k == 0)
                break;

                ans.push_back(bucket);
                k--;
            }
       }

       return ans;
    }
};
