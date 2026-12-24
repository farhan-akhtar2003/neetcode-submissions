class Solution {
public:
/*
=========================================APPROACH=======================================
                         [] (idx=1)
                        /          \
                  INC 1            EXC 1 // include 1st ele -> idx+1 for atmost one time selection only -> pop for backtrack -> exclude for next ele
                  [1]               []
                idx=2              idx=2
                /   \              /   \
           INC 2   EXC 2       INC 2   EXC 2
          [1,2]    [1]          [2]      []
          STORE   idx=3        idx=3    idx=3 // vec.size==k return and push 
                   /  \         /  \
               INC 3 EXC 3  INC 3 EXC 3
               [1,3] [1]    [2,3] [2]
               STORE idx=4  STORE idx=4
                      |             |
                   INC 4         INC 4
                   [1,4]         [2,4]
                   STORE         STORE

Final combinations:[1,2], [1,3], [1,4], [2,3], [2,4], [3,4]
====================================END OF APPROACH=====================================
TC: O(k * C(n,k)) — k elements copied for each valid combination
SC: O(k) rec stack + vec space; O(k * C(n,k)) output space
*/
    void backtrack(int n, int k, int idx, vector<int>& vec, vector<vector<int>>& ans) {
        if (vec.size() == k) {
            ans.push_back(vec);
            return;
        }
        if (idx > n || vec.size() > k) return;

        // include - Pick an element increase idx so that selection is atmost once
        vec.push_back(idx);
        backtrack(n, k, idx + 1, vec, ans);

        // backtrack - remove the selected one
        vec.pop_back();
        // exclude - go to the next element in n ele array
        backtrack(n, k, idx + 1, vec, ans);
    }

    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> ans;
        vector<int> vec;
        backtrack(n, k, 1, vec, ans);
        return ans;
    }
};