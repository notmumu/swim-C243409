#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int swimInWater(vector<vector<int>>& grid) {

        int n = grid.size();

        vector<vector<int>> dist(n, vector<int>(n, INT_MAX));

        priority_queue<
            tuple<int,int,int>,
            vector<tuple<int,int,int>>,
            greater<tuple<int,int,int>>
        > pq;

        pq.push(make_tuple(grid[0][0], 0, 0));
        dist[0][0] = grid[0][0];

        int dx[4] = {1, -1, 0, 0};
        int dy[4] = {0, 0, 1, -1};

        while (!pq.empty()) {

            tuple<int,int,int> cur = pq.top();
            pq.pop();

            int t = get<0>(cur);
            int x = get<1>(cur);
            int y = get<2>(cur);

            if (x == n - 1 && y == n - 1)
                return t;

            if (t > dist[x][y])
                continue;

            for (int i = 0; i < 4; i++) {

                int nx = x + dx[i];
                int ny = y + dy[i];

                if (nx >= 0 && ny >= 0 && nx < n && ny < n) {

                    int nt = max(t, grid[nx][ny]);

                    if (nt < dist[nx][ny]) {
                        dist[nx][ny] = nt;
                        pq.push(make_tuple(nt, nx, ny));
                    }
                }
            }
        }

        return -1;
    }
};

int main() {

    int n;
    cin >> n;

    vector<vector<int>> grid(n, vector<int>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
        }
    }

    Solution obj;
    cout << obj.swimInWater(grid) << endl;

    return 0;
}
