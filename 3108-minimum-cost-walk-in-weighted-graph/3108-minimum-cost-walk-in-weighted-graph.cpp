class Solution {
public:
    vector<int> par;
    vector<int> cost;

    int find(int x) {
        if (par[x] == x) return x;
        return par[x] = find(par[x]);
    }

    vector<int> minimumCost(int n, vector<vector<int>>& edges, vector<vector<int>>& query) {
        par.resize(n);
        cost.resize(n, -1);

        for (int i = 0; i < n; i++) {
            par[i] = i;
        }

        for (auto &ele : edges) {
            int rootU = find(ele[0]);
            int rootV = find(ele[1]);
            int wt = ele[2];

            if (rootU != rootV) {
                par[rootU] = rootV;         // rootV is the new root
                cost[rootV] &= cost[rootU]; // merge cost into the new root
            }
            cost[rootV] &= wt;              // always apply wt, even if already connected
        }

        vector<int> res;
        res.reserve(query.size());

        for (auto &ele : query) {
            int par_u = find(ele[0]);
            int par_v = find(ele[1]);

            if (par_u == par_v) {
                res.push_back(cost[par_u]);
            } else {
                res.push_back(-1);
            }
        }

        return res;
    }
};