class Solution {
public:
    long long minimumCost(string source, string target, vector<char>& original, vector<char>& changed, vector<int>& cost) {
        const long long INF = 1e15;
        vector<vector<long long>> warsall(26, vector<long long>(26, INF));

        for (int i = 0; i < 26; i++) {
            warsall[i][i] = 0;
        }

        int n = cost.size();
        for (int i = 0; i < n; i++) {
            int u = original[i] - 'a';
            int v = changed[i] - 'a';
            warsall[u][v] = min(warsall[u][v], (long long)cost[i]);
        }

        for (int k = 0; k < 26; k++) {
            for (int i = 0; i < 26; i++) {
                for (int j = 0; j < 26; j++) {
                    warsall[i][j] = min(warsall[i][j], warsall[i][k] + warsall[k][j]);
                }
            }
        }

        int m = source.size();
        
        long long mnCost = 0;

        for (int i = 0; i < m; i++) {
            if (source[i] == target[i]) continue;

            long long d = warsall[source[i] - 'a'][target[i] - 'a'];
            if (d == INF) return -1;
            mnCost += d;
        }

        return mnCost;
    }
};