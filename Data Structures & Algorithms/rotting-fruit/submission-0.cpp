class Solution {
public:

    bool valid(int x, int y, int n, int m){
        return (x >= 0 && x < n) && (y >= 0 && y < m);
    }

    int orangesRotting(vector<vector<int>>& grid) {
        int timestamp  = 0;
        int total_bananas = 0;
        queue<pair<int, int>> que;
        int n = grid.size(), m = grid[0].size();
        vector<pair<int, int>> moves = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
        vector<vector<bool>> visited;
        for(int i = 0; i < grid.size(); ++i){
            visited.push_back(vector(m, false));
        }
        
        for(int i = 0; i < n; ++i){
            for(int j = 0; j < m; ++j){
                if(grid[i][j] == 2){
                    que.push({i, j});
                    visited[i][j] = true;
                }
                if(grid[i][j] == 1)
                    total_bananas++;
            }
        }
        while(!que.empty()){
            int s = que.size();
            bool rotted = false;
            for(int i = 1; i <= s; ++i){
                auto point = que.front();
                que.pop();
                // verify the neighbours 
                for(auto move: moves){
                    int x = point.first + move.first;
                    int y = point.second + move.second;
                    if(valid(x, y, n, m) && grid[x][y] == 1 && !visited[x][y]){
                        que.push({x, y});
                        visited[x][y] = true;
                        total_bananas--;
                        rotted = true;
                    }
                }
            }
            if(rotted)timestamp++;
        }
        return total_bananas == 0 ? timestamp : -1; 
    }
};
