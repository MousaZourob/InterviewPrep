class Solution {
    class UF {
        std::vector<int> parent_{};
        std::vector<int> size_{};
    public:
        UF(int n) {
            parent_.resize(n);
            size_.resize(n, 1);

            for (int i = 0; i < n; ++i) {
                parent_[i] = i;
            }
        }

        int find(int x) {
            while (parent_[x] != x) {
                parent_[x] = parent_[parent_[x]];
                x = parent_[x];
            }

            return x;
        }

        void unite(int x, int y) {
            x = find(x);
            y = find(y);

            if (x == y) {
                return;
            }

            if (size_[y] > size_[x]) {
                std::swap(x, y);
            }

            parent_[y] = x;
            size_[x] += size_[y];
        }
    };
    
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        UF uf(s.size());

        for (auto& pair : pairs) {
            uf.unite(pair[0], pair[1]);
        }

        std::unordered_map<int, std::vector<int>> groups;


        for (int i = 0; i < s.size(); ++i) {
            groups[uf.find(i)].push_back(i);
        }
        
        for (auto& [root, component] : groups) {
            std::string chars;
            
            for (int i : component) {
                chars.push_back(s[i]);
            }

            std::ranges::sort(chars);
            
            for (int i = 0; i < component.size(); ++i) {
                s[component[i]] = chars[i];
            }
        }

        return s;
    }
};