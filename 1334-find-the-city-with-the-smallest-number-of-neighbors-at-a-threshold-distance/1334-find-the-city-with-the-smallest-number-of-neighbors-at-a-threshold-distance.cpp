class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        vector<vector<int>> warsall(n,vector<int> (n,INT_MAX));

        for(auto &ele : edges){
            int u = ele[0];
            int v = ele[1];

            int wt = ele[2];

            warsall[u][v] = wt;
            warsall[v][u] = wt;
        }

        for(int i = 0; i < n; i++) warsall[i][i] = 0;



        for(int k = 0; k < n; k++){
            for(int i = 0; i < n; i++){
                for(int j = 0; j < n; j++){
                    if(warsall[i][k] == INT_MAX || warsall[k][j] == INT_MAX) continue;
                    warsall[i][j] = min(warsall[i][j],warsall[i][k] + warsall[k][j]);
                }
            }
        }

        int mnCount = INT_MAX;

        int city = 0;


        for(int i = 0; i < n; i++){
            int count = 0;
            for(int j = 0; j < n; j++){
                if(warsall[i][j] <= distanceThreshold) count++;
            }

            if(mnCount >= count){
                mnCount = count;
                city = i;
            }
        }

        return city;
    }
};