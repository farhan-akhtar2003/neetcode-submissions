class Solution {
   public:
    /*
    =========================================APPROACH=======================================
    1. Start from every cell matching word[0].
    2. If current cell matches word[z] and is not visited: Mark cell visited.
    3. Explore 4 directions (up, down, left, right) for next character.
    4. Use OR (||) → if any direction finds complete word, return true at first no need to explore
    furthers
    5. Backtrack → unmark current cell so other paths can reuse it.
    6. If z == word.size() → entire word found.

    board = [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]], word = "ABCCED"
                     A(0,0)
                        |
                        B(0,1)
                        |
                        C(0,2)
                        |
                        C(1,2)
                        |
                        E(2,2)
                        |
                        D(2,1)
                        |
                      FOUND!
    TC: O(m * n * 4 * 3^(L-1)) worst case trying every cell; after first move, max 3 valid
    directions. SC: O(m * n + L) vis 2d array + recursion stack.
    ====================================END OF APPROACH=====================================
    */

    int n = 0, m = 0;

    bool backtrack(vector<vector<char>>& board, int i, int j, vector<vector<bool>>& vis,
                   string& word, int z) {
        if (z == word.size()) return true;
        if (i < 0 || j < 0 || i >= m || j >= n) return false;

        if (board[i][j] == word[z] && vis[i][j] == false) {
            // STEP-1 do something
            vis[i][j] = true;

            // STEP-2 explore
            bool flag =  // take OR as in any case if found break the loop no
                         // need to explore further
                backtrack(board, i + 1, j, vis, word, z + 1) ||
                backtrack(board, i - 1, j, vis, word, z + 1) ||
                backtrack(board, i, j + 1, vis, word, z + 1) ||
                backtrack(board, i, j - 1, vis, word, z + 1);

            // STEP-3 revert step-1 and further explore
            vis[i][j] = false;

            return flag;
        }
        return false;
    }

    bool exist(vector<vector<char>>& board, string word) {
        n = board[0].size();  // columns ==> j
        m = board.size();     // rows ==> i
        vector<vector<bool>> vis(m, vector<bool>(n, false));

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (board[i][j] == word[0] && backtrack(board, i, j, vis, word, 0)) return true;
            }
        }
        return false;
    }
};