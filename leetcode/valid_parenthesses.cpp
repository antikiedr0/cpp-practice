#include <iostream>
#include <stack>
#include <unordered_map>

class Solution {
   public:
    std::unordered_map<char, char> mapa = {{')', '('}, {'}', '{'}, {']', '['}};
    std::stack<char> stos;
    bool test(std::string s) {
        int was_poped = 0;
        for (int i = 0; i < s.size(); i++) {
            was_poped = 0;
            if (!stos.empty()) {
                if (stos.top() == mapa[s[i]]) {
                    stos.pop();
                    was_poped = 1;
                }
            }
            if (was_poped == 0) {
                stos.push(s[i]);
            }
        }
        return stos.empty();;
    };
};
int main() {
    Solution s1;
    s1.test("{{}}]");
    return 0;
}
