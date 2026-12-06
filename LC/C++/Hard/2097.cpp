// input:
// pairs of start and end in ints
// assume valid input
// output: 
// valid sequence of pairs
// am i printing this out or is returning a vec fine?
// returning a vec is fine
// approach:
// build an adj list where start is parent and end is child
// find the source node 
// backtrack through neighbours if get to end return ans
// getting to end is size of curr array for backtracking is equal to n

class Solution {
    std::unordered_map<int, std::vector<int>> adjList_;
    std::unordered_map<int, int> inDegrees_;
    std::unordered_map<int, int> outDegrees_;

    std::vector<std::vector<int>> ans_;

    void dfs(int curr) {
        auto& neighs = adjList_[curr];

        while (!neighs.empty()) {
            int neigh = neighs.back();
            neighs.pop_back();
            dfs(neigh);
            ans_.push_back({curr, neigh});
        }
    }

public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        for (auto& pair : pairs) {
            int x = pair[0];
            int y = pair[1];

            adjList_[x].push_back(y);
            inDegrees_[y]++;
            outDegrees_[x]++;
        }
        
        int source = -1;
        for (auto& [x, y] : outDegrees_) {
            if (outDegrees_[x] - inDegrees_[x] == 1) {
                source = x;
            }
        }
        if (source == -1) {
            source = outDegrees_.begin()->first;
        }

        dfs(source);

        std::ranges::reverse(ans_);
        return ans_;
    }
};