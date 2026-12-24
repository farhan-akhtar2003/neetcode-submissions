class Solution {
public:
/*
=========================================APPROACH=======================================
1. Use for-loop BACKTRACKING to try every unused element at each level.
2. Add element to vec and mark it used.
3. Recursively explore next position.
4. Backtrack → remove element from vec and its tracking.
5. When vec.size() == n → one permutation is ready. Store it.

TREE (nums = [1,2,3]):
                         []
                   /     |     \
                 1       2       3.  // more than 2 aka not just include/exclude child node and cases 
               /   \   /   \   /   \
             12    13  21   23  31   32
              |     |   |    |   |    |
             123   132 213  231 312  321 // all permutations

TC: O(n * n!) -> n! permutations, each copied in O(n)
SC: O(n) -> recursion stack + vec + set
====================================END OF APPROACH=====================================
*/

    int n = 0;

    // For-loop backtracking aka to handle multiple child nodes more than 2 for a NODE 
    void backtrack(vector<int>& nums, vector<int>& vec, unordered_set<int>& st, vector<vector<int>>& ans) {
        if (vec.size() == n) {
            ans.push_back(vec);
            return;
        }

        for (int i = 0; i < n; i++) {
            if (st.find(nums[i]) == st.end()) { // ele is used at most once only

                // StEP-1 Do something
                vec.push_back(nums[i]);
                st.insert(nums[i]); // add ele for atmost once only used tracking

                // STEP-2 Explore
                backtrack(nums, vec, st, ans);

                // STEP-3 Revert STEP-1 & further explore
                st.erase(nums[i]);
                vec.pop_back();
            }
        }
    }

    vector<vector<int>> permute(vector<int>& nums) {
        n = nums.size();
        vector<vector<int>> ans;
        vector<int> vec;
        unordered_set<int> st; // only used for tracking aka ele is used atmost once only
        backtrack(nums, vec, st, ans);
        return ans;
    }
};