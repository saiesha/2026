class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> mp;
        vector<int> ans;

        for(auto num: nums)
        {
            mp[num]++;
        }
        //Done with building character frequency hashmap

        //Create a heap/priority queue
        auto comparator = [&mp](int a, int b){return mp[a] > mp[b];};
        priority_queue<int, vector<int>, decltype(comparator)> heap(comparator);

        for(auto it: mp)
        {
            heap.push(it.first);
            if(heap.size() > k)
            heap.pop();
        }

        for(int i = 1; i <= k; i++)
        {
            ans.push_back(heap.top());
            heap.pop();
        }

        return ans;
    }
};
