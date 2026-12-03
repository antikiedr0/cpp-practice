#include <math.h>

#include <iostream>

class Solution {
   public:
    int mySqrt(int x) { return floor(sqrt(x)); }
};

int main() {
    Solution s1;
    std::cout << s1.mySqrt(8);
    return 0;
}
