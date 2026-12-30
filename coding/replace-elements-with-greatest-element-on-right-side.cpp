class Solution {
public:
    vector<int> replaceElements(vector<int>& arr) {
        int n = arr.size()-1;
        int maxR = arr[n];
        arr[n] = -1;

        for(int i = n-1; i >= 0; i--)
        {
            int temp = maxR; // Store for updating the current element with the max element from right till now.
            maxR = max(arr[i], maxR); //The max right is updated with new maximum value
            arr[i] = temp;
        }

        return arr;
    }
};
