// Binary search for the first bad version and keep updating the "bad" variable to denote the answer

// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        int low = 1;
        int high = n;

        int bad = high;
        while(low <= high)
        {
            int mid = (int)low+(high-low)/2;
            if(isBadVersion(mid))
            {
                bad = min(mid, bad);
                high = mid-1;
            }
            else
            {
                low = mid+1;
            }
        }

        return bad;
    }
};
