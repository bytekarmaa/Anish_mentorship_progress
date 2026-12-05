class Solution {
public:
    vector<int> countOfPairs(int n, int x, int y) {
        vector<vector<int>> warsall(n, vector<int>(n, 1e9));

       
        x--;
        y--;

      
        for (int i = 0; i < n - 1; i++) {
            warsall[i][i + 1] = 1;
            warsall[i + 1][i] = 1;
        }

       
       
            warsall[x][y] = 1;
            warsall[y][x] = 1;
        

      
        for (int i = 0; i < n; i++) {
            warsall[i][i] = 0;
        }

        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    warsall[i][j] = min(warsall[i][j], warsall[i][k] + warsall[k][j]);
                }
            }
        }

        vector<int> res(n, 0);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i == j) continue;
                int val = warsall[i][j];
                res[val - 1]++;
            }
        }

        return res;
    }
};