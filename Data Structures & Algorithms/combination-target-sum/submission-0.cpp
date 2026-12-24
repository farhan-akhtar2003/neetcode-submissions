class Solution {
   public:
    /*
                             [] (7)  TARGET IS 7
                           /       \
                      INC 2         EXC 2  // include with no increase in idx so that re used -> pop
       -> next element
                    - [2]             [] (7)
                      (5)              idx=1 // poped -> idx+1 aka next element
                     /   \
                 INC 2   EXC 2
                  [2,2]   [2] (5)
                 - (3)     idx=1
                    |       /    \
                 INC 2   INC 3   EXC 3
                [2,2,2]  [2,3]     [2]
                  -(1)    -(2)      (5)
                    |       |        |
                  DEAD   INC 3    INC 3
                         [2,3,3]   [2,3]
                           (-1)     (2)
                           DEAD
    */
    void backtrack(vector<int> nums, int target, int idx, vector<int>& vec,
                   vector<vector<int>>& ans) {
        if (target == 0) {
            ans.push_back(vec);
            return;
        }
        if (idx >= nums.size() || target < 0) return;

        // include - Pick same element again → same index
        vec.push_back(nums[idx]);
        backtrack(nums, target - nums[idx], idx, vec,
                  ans);  // dont increase idx+1 else it will restrict use of element atmost once we
                         // need atleast once here aka duplicates or re use.

        // backtrack - remove the selected one
        vec.pop_back();
        // exclude - go to the next element of array
        backtrack(nums, target, idx + 1, vec, ans);
    }

    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        vector<vector<int>> ans;
        vector<int> vec;
        backtrack(candidates, target, 0, vec, ans);
        return ans;
    }
};