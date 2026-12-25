class Solution {
   public:
    int n = 0;

    // For-loop backtracking aka to handle multiple child nodes more than 2 for
    // a NODE
    void backtrack(vector<int>& nums, vector<int>& vec, vector<bool>& vis, set<vector<int>>& st) {
        if (vec.size() == n) {
            st.insert(vec);
            return;
        }

        for (int i = 0; i < n; i++) {
            // step-1 do something
            if (vis[i] == false) {
                vec.push_back(nums[i]);
                vis[i] = true;

                // step-2 explore
                backtrack(nums, vec, vis, st);

                // step-3 revert step-1 & further explore
                vis[i] = false;
                vec.pop_back();
            }
        }
    }

    vector<vector<int>> permuteUnique(vector<int>& nums) {
        n = nums.size();
        set<vector<int>> st;
        vector<int> vec;
        vector<bool> vis(n, false);
        backtrack(nums, vec, vis, st);
        vector<vector<int>> ans(st.begin(), st.end());
        return ans;
    }
};