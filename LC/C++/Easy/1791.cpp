class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        auto& first = edges[0];
        auto& second = edges[1];

        return (
            first[0] == second[0] || first[0] == second[1]
        ) ? first[0] : first[1];
    }
};
