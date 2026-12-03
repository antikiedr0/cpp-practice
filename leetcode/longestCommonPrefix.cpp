#include <iostream>
#include <string>
#include <vector>

class Solution {
   public:
    std::string longestCommonPrefix(std::vector<std::string>& strs) {
        if (strs.empty()) {
            return "";
        }
        std::string prefix = "";

        for (int i = 0; i < strs[0].size(); i++) {
            char target = strs[0][i];
            for (int j = 1; j < strs.size(); j++) {
                if (target != strs[j][i]) {
                    std::cout << prefix;
                    return "";
                }
            }
            prefix += target;
        }
        return prefix;
    };
};
int main() {
    Solution s1;
    std::vector<std::string> input = {"flok", "dupa", "floest"};
    s1.test(input);
    return 0;
}
