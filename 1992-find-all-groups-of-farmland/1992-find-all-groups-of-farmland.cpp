
class Solution {
public:
    void dfs(vector<vector<int>>& land, int r, int c,
             int &maxR, int &maxC) {

        int m = land.size();
        int n = land[0].size();

        land[r][c] = 0;

        maxR = max(maxR, r);
        maxC = max(maxC, c);

        int dr[] = {0, 1};
        int dc[] = {1, 0};

        for (int i = 0; i < 2; i++) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr < m && nc < n && land[nr][nc] == 1) {
                dfs(land, nr, nc, maxR, maxC);
            }
        }
    }

    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size();
        int n = land[0].size();

        vector<vector<int>> ans;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (land[i][j] == 1) {
                    int maxR = i;
                    int maxC = j;

                    dfs(land, i, j, maxR, maxC);

                    ans.push_back({i, j, maxR, maxC});
                }
            }
        }

        return ans;
    }
};
