class Solution {
public:
    
    void backtrack(vector<int> nums, int idx, vector<int>& currArray, set<vector<int>>& st) {
        if (idx == nums.size()) {
            st.insert(currArray);
            return;
        }

        // INCLUDE: Create left child by adding current element
        currArray.push_back(nums[idx]);
        backtrack(nums, idx + 1, currArray, st); // 1st child

        currArray.pop_back(); // BACKTRACK: Undo inclusion before exploring other choice
        // EXCLUDE: Create right child without adding current element
        backtrack(nums, idx + 1, currArray, st); // 2nd child of every node
    }

    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        set<vector<int>> st;
        vector<int> currArray;
        sort(nums.begin(),nums.end());
        backtrack(nums, 0, currArray, st);
        vector<vector<int>> ans(st.begin(), st.end());;
        return ans;
    }
};