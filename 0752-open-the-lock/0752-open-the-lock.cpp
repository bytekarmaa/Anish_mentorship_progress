class Solution {
public:
    int openLock(vector<string>& deadends, string target) {
        unordered_set<string> st(begin(deadends),end(deadends));

        queue<string> pq;

        pq.push("0000");

        int level = 0;


        while(!pq.empty()){
            int n = pq.size();

            while(n--){
                string curr = pq.front();
                pq.pop();

                if(st.count(curr)) continue;

                if(curr == target) return level;

                st.insert(curr);


                for(int i = 0; i < 4; i++)
                {
                    char ch = curr[i];

                    char dec = ch == '0' ? '9' : ch - 1;
                    char inc = ch == '9' ? '0' : ch + 1;

                    string temp = curr;

                    temp[i] = dec;

                    pq.push(temp);

                    temp[i] = inc;

                    pq.push(temp);
                }
            }

            level++;
        }

        return -1;
    }
};