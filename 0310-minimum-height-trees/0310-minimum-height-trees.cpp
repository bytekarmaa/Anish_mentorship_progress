class Solution {
public:
    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
        if (n == 1) return {0}; // Base case

        vector<int> deg(n, 0);
        vector<vector<int>> adj(n); 

        for (auto &ele : edges) {
            int u = ele[0];
            int v = ele[1];
            deg[u]++;
            deg[v]++;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        queue<int> q;
        for (int i = 0; i < n; i++) {
            if (deg[i] == 1) {
                q.push(i);
            }
        }

        vector<int> path;
        while (!q.empty()) {
            int size = q.size();
            path.clear(); 

            while (size--) {
                int node = q.front();
                q.pop();
                path.push_back(node);

                for (int &nei : adj[node]) {
                    deg[nei]--;
                    if (deg[nei] == 1) { 
                        q.push(nei);
                    }
                }
            }
        }

        return path;
    }
};