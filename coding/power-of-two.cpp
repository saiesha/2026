//n & (n-1) = 0 incase n is a power of 2

class Solution {
public:
    bool isPowerOfTwo(int n) {
        return ((n>0)&&((n&(n-1))==0));
    }
};
