class Solution {
public:
/*
=========================================APPROACH=======================================
 Sort array to group duplicate elements together for no whole array iterations for finding duplicates.
 INCLUDE: Pick nums[idx], decrease target, recurse with idx + 1.
 BACKTRACK: Remove selected element using pop_back().
 EXCLUDE: Skip current element and all its duplicates.
 Recurse from nextIdx.
 Skipping duplicates on EXCLUDE → no duplicate combinations.

TC: O(n*2^n) including copying valid combinations
SC: O(n) recursion + vec
====================================END OF APPROACH=====================================
                         [] (T=8, idx=0)
                       /                 \
                  INC 1                 EXC 1
                [1] (T=7)              [] (T=8)
                 idx=1                  idx=2
                /      \               /      \
           INC 1      EXC 1         INC 2     EXC 2
          [1,1](6)    [1](7)       [2](6)      [](8)
            idx=2      idx=2         idx=3      idx=3
           /   \       /   \         /   \      /   \
       INC 2  EXC 2 INC 2 EXC 2   INC 5 EXC 5 INC 5 EXC 5
       [1,1,2] [1,1] [1,2] [1]    [2,5] [2]   [5]   []
         (4)    (6)   (5)  (7)     (1)   (6)  (3)  (8)

Continue valid branches:
[1,1,2] (T=4)
    EXCLUDE remaining → no valid combination

[1,2] (T=5)
    INCLUDE 5 → [1,2,5] (T=0) STORE

[2] (T=6)
    INCLUDE 5 → [2,5] (T=1)
        EXCLUDE 6 → ...
    INCLUDE 6 → [2,6] (T=0) STORE

[] (T=8)
    INCLUDE 5 → [5] (T=3)
        INCLUDE 6 → DEAD
        INCLUDE 7 → DEAD
    INCLUDE 6 → [6] (T=2)
        INCLUDE 7 → DEAD
    INCLUDE 7 → [7] (T=1) DEAD

Other valid branch:
[1] (T=7)
    INCLUDE 7 → [1,7] (T=0) STORE
*/
    void backtrack(vector<int> nums, int target, int idx, vector<int>& vec, vector<vector<int>>& ans) {
        if (target == 0) {
            ans.push_back(vec);
            return;
        }
        if (idx >= nums.size() || target < 0) return;

        // INCLUDE current element
        vec.push_back(nums[idx]);
        backtrack(nums, target - nums[idx], idx + 1, vec, ans); // idx+1 so that atmost 1 selection only
        
        // BACKTRACK
        vec.pop_back();

        // EXCLUDE current element and skip duplicates
        int nextIdx = idx + 1;
        while (nextIdx < nums.size() && nums[nextIdx] == nums[idx]) {
            nextIdx++;
        }
        backtrack(nums, target, nextIdx, vec, ans);
    }

    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        vector<vector<int>> ans;
        vector<int> vec;
        sort(candidates.begin(), candidates.end()); // sort for finding similar or duplicate elements in next go
        backtrack(candidates, target, 0, vec, ans);
        return ans;
    }
};