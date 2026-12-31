class Solution {
public:
    vector<long long> minCost(int n, vector<vector<int>>& roads, vector<int>& appleCost, int k) {
        std::vector<std::vector<std::pair<int, int>>> adjList(n + 1);

        for (auto& edge : roads) {
            int& a = edge[0];
            int& b = edge[1];
            int& cost = edge[2];

            adjList[a].emplace_back(b, cost);
            adjList[b].emplace_back(a, cost);
        }

        // dijkstra
        std::vector<long long> ans(n);

        for (size_t i = 1; i <= n; ++i) {
            using State = std::pair<long long, int>;
            std::priority_queue<State, std::vector<State>, std::greater<State>> q;
            
            std::vector<long long> dist(n + 1, std::numeric_limits<int>::max());
            dist[i] = 0;

            q.emplace(0, i);

            while (!q.empty()) {
                auto [cost, curr] = q.top();
                q.pop();

                if (dist[curr] < cost) {
                    continue;
                }

                for (auto& [neigh, nCost] : adjList[curr]) {
                    if (dist[neigh] > nCost + cost) {
                        dist[neigh] = nCost + cost;
                        q.emplace(nCost + cost, neigh);
                    }
                }
            }

            long long min = std::numeric_limits<long long>::max();
            
            for (size_t i = 1; i <= n; ++i) {
                min = std::min(min, dist[i] + appleCost[i - 1] + dist[i] * k);
            }

            ans[i - 1] = min;
        }

        return ans;
    }
};