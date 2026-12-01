class Solution {
    class UF {
        std::vector<int> parent_;
        std::vector<int> size_;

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
                x = parent_[x];
            }

            return x;
        }

        void unite(int x, int y) {
            x = find(x);
            y = find(y);

            if (x == y) return;

            if (size_[x] < size_[y]) {
                std::swap(x, y);
            }

            parent_[y] = x;
            size_[x] += size_[y];
        }
    };
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        UF uf{n};
        std::vector<bool> ans{};
        
        for (auto& req : requests) {
            int x = uf.find(req[0]);
            int y = uf.find(req[1]);

            bool allowed = true;

            if (x != y) {
                for (auto& r : restrictions) {
                    int a = uf.find(r[0]);
                    int b = uf.find(r[1]);

                    if ((x == a && y == b) || (x == b && y == a)) {
                        allowed = false;
                        break;
                    }
                }
            }

            if (allowed) {
                uf.unite(x, y);
            }

            ans.push_back(allowed);
        }

        return ans;
    }
};