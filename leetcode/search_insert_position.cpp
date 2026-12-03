#include <iostream>
#include <vector>

class Solution {
   public:
    int searchInsert(std::vector<int>& nums, int target) {
        for (int i = 0; i < nums.size(); i++) {
            if (target <= nums[i]) {
                return i;
            }
        };
        return static_cast<int>(nums.size());
    };
};

int main() {
    Solution s1;
    int target = 2;
    std::vector<int> nums = {1, 3, 5, 6};
    std::cout << s1.searchInsert(nums, target);
    return 0;
}
