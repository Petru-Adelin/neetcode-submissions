class Solution {
public:


    bool valid(int x, int y, int n, int m){
        return (x >= 0 && x < n) && (y >= 0 && y < m);
    }
    
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& h){
        int dx[] = {-1, 0, 1, 0};
        int dy[] = {0, 1, 0, -1};
        int n = h.size(), m = h[0].size();
        vector<vector<bool>> pac(n, vector(m, false)), alt(n, vector(m, false));

        auto flood = [&](vector<vector<bool>>& visited, vector<pair<int, int>> st){
            for(auto [x, y]: st) visited[x][y] = true;
            while(!st.empty()){
                auto [x, y] = st.back();
                st.pop_back();
                for(int k = 0; k < 4; ++k){
                    int i = dx[k] + x;
                    int j = dy[k] + y;
                    if(valid(i, j, n, m) && h[i][j] >= h[x][y] && !visited[i][j]){
                        visited[i][j] = true;
                        st.push_back({i, j});
                    }
                }
            }
        };
        vector<pair<int, int>> paci, atla;
        for(int i = 0; i < n; ++i){paci.push_back({i, 0}); atla.push_back({i, m-1});}
        for(int j = 0; j < m ; ++j){paci.push_back({0, j}); atla.push_back({n-1, j});}
        flood(pac, paci);
        flood(alt, atla);

        vector<vector<int>> res;
        for(int i = 0; i < n; ++i){
            for(int j = 0; j < m; ++j){
                if(pac[i][j] && alt[i][j])
                    res.push_back({i, j});
            }
        }
        return res;
    }
};

