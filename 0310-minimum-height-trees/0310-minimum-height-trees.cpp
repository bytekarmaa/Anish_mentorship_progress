class Solution {
public:
    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
        if (n == 1) return {0};

        vector<int> deg(n, 0);
        vector<vector<int>> adj(n);

        for (auto &ele : edges) {
            int u = ele[0], v = ele[1];
            deg[u]++;
            deg[v]++;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        queue<int> q;
        for (int i = 0; i < n; i++) {
            if (deg[i] == 1) q.push(i);
        }

        int remainingNodes = n;
        while (remainingNodes > 2) {
            int size = q.size();
            remainingNodes -= size; // Current level ke leaves hata do

            while (size--) {
                int node = q.front();
                q.pop();

                for (int &nei : adj[node]) {
                    deg[nei]--;
                    if (deg[nei] == 1) {
                        q.push(nei);
                    }
                }
            }
        }

        // Queue mein bache hue 1 ya 2 nodes hi seedha answer hain
        vector<int> res;
        while (!q.empty()) {
            res.push_back(q.front());
            q.pop();
        }

        return res;
    }
};