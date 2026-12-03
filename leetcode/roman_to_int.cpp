#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

class Solution {
   public:
    std::unordered_map<char, int> roman_numbers = {{'I', 1},   {'V', 5},   {'X', 10},  {'L', 50},
                                                   {'C', 100}, {'D', 500}, {'M', 1000}};
    int simple_roman_to_int(std::string s) { return roman_numbers[s[0]]; }

    std::vector<int> roman_to_int_vec(std::string s) {
        std::vector<int> result;
        result.reserve(s.size());
        for (int i = 0; i < s.size(); i++) {
            result.push_back(roman_numbers[s[i]]);
        }
        return result;
    };

    int romanToInt(std::string s) {
        std::vector<int> vector1 = roman_to_int_vec(s);
        int sum = 0;
        sum += vector1[0];
        for (int i = 1; i < vector1.size(); i++) {
            if (vector1[i] <= vector1[i - 1]) {
                sum += vector1[i];
            } else {
                sum += vector1[i] - (2 * vector1[i - 1]);
            }
        }
        return sum;
    }
};

int main() {
    Solution s1;
    std::string s = "XIIX";
    std::vector<int> vec = s1.roman_to_int_vec(s);
    int final = s1.romanToInt(s);
    std::cout << final;
    return 0;
}
