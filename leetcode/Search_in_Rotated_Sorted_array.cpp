#include <iostream>
#include <vector>

class Solution {
   public:
    int search(std::vector<int>& nums, int target) {
        for (int i = 0; i < nums.size(); i++) {
            if (nums[i] == target) {
                return i;
            } else if (nums[i] > nums[i + 1]) {
                return i + target + 1;
            } else {
                return -1;
            }
        }
        return -1;
    };
};

int main() {
    Solution s1;
    std::vector<int> nums = {4, 5, 6, 7, 0, 1, 2};
    std::vector<int> nums2 = {1};
    int target = 0;
    std::cout << s1.search(nums, target);
    return 0;
}
