class Solution {
public:
    int numberOfSets(int n, int maxDistance, vector<vector<int>>& roads) {
        int totalSets = (1 << n);
        int count = 0;

        for (int mask = 0; mask < totalSets; mask++) {
            vector<vector<int>> warsall(n, vector<int>(n, 1e9));

            for (auto &ele : roads) {
                int u = ele[0];
                int v = ele[1];
                int wt = ele[2];

                if (((mask >> u) & 1) && ((mask >> v) & 1)) {
                    warsall[u][v] = min(warsall[u][v], wt);
                    warsall[v][u] = min(warsall[v][u], wt);
                }
            }

            for (int i = 0; i < n; i++) {
                warsall[i][i] = 0;
            }

            // Floyd-Warshall
            for (int k = 0; k < n; k++) {
                for (int i = 0; i < n; i++) {
                    for (int j = 0; j < n; j++) {
                        if (warsall[i][k] == 1e9 || warsall[k][j] == 1e9) continue;
                        warsall[i][j] = min(warsall[i][j], warsall[i][k] + warsall[k][j]);
                    }
                }
            }

            bool ok = true;

            // Sirf active branches (jo mask mein hain) ko check karo
            for (int i = 0; i < n; i++) {
                if (!((mask >> i) & 1)) continue;
                for (int j = i + 1; j < n; j++) {
                    if (!((mask >> j) & 1)) continue;

                    if (warsall[i][j] > maxDistance) {
                        ok = false;
                        break;
                    }
                }
                if (!ok) break;
            }

            if (ok) count++;
        }

        return count;
    }
};