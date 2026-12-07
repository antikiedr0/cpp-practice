#include <iostream>
#include <vector>

class Solution {
   public:
    int searchInsert(std::vector<int>& nums, int target) {
        for (int i = 0; i < nums.size(); i++) {
            if (nums[i] == target) {
                return i;
            } else if (nums[i] > target) {
                return i;
            }
        }
        return nums.size();
    }
};

int main() {
    std::vector<int> numbers = {
        1,
        3,
        5,
        6,
    };
    int target = 7;
    Solution s1;
    std::cout << s1.searchInsert(numbers, target);
    return 0;
}
