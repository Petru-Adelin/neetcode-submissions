
class Solution {
public:

    bool valid(int x, int y, int n, int m){
        return (x >= 0 && x < n) && (y >= 0 && y < m);
    }

    void solve(vector<vector<char>>& board) {

        int n = board.size();
        int m = board[0].size();
        int dx[] = {-1, 0, 1, 0};
        int dy[] = {0, -1, 0, 1};

        auto reaching = [&](vector<vector<bool>>& reachable, vector<pair<int, int>>st){
            for(auto [x, y]: st) reachable[x][y] = true;
            while(!st.empty()){
                auto [x, y] = st.back();
                st.pop_back();
                for(int k = 0; k < 4; k++){
                    int i = dx[k] + x;
                    int j = dy[k] + y;
                    if(valid(i, j, n, m) && !reachable[i][j] && board[i][j] == 'O'){
                        reachable[i][j] = true;
                        st.push_back({i, j});
                    }
                }
            }
        };

        vector<vector<bool>> reachable(n, vector(m, false));
        vector<pair<int, int>> edges;
        vector<pair<int, int>>corners = {{0, 0}, {0, m-1}, {n-1, m-1}, {n-1, 0}};
        for(auto [x, y]: corners){
            if(board[x][y] == 'O')
                edges.push_back({x, y});
        }
        for(int i = 1; i < n-1; ++i){if(board[i][0] == 'O') edges.push_back({i, 0}); if(board[i][m-1] == 'O')edges.push_back({i, m-1});}
        for(int j = 1; j < m-1; ++j){if(board[0][j] == 'O')edges.push_back({0, j}); if(board[n-1][j] == 'O')edges.push_back({n-1, j});}
        reaching(reachable, edges);

        for(int i = 0; i < n; ++i){
            for(int j = 0; j < m; ++j){
                if(board[i][j] == 'O' && !reachable[i][j])
                    board[i][j] = 'X';
            }
        }
    }
};