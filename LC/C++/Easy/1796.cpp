class Solution {
public:
    int secondHighest(string s) {
        int first = -1;
        int second = -1;

        for (auto& c : s) {
            if (isdigit(c)) {
                if (first < c - '0') {
                    second = first;
                    first = c - '0';
                } else if (second < c - '0' && first != c - '0') {
                    second = c - '0';
                }
            }
        }

        return second;
    }
};