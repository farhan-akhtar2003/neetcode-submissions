class Solution {
   public:
    /*
    =========================================APPROACH=======================================
    1. Start recursion at index 0 with an empty single currArray.
    2. If idx == nums.size(), store currArray in 2D array & return.
    3. INCLUDE: Add nums[idx] to currArray and recurse for next index.
    4. BACKTRACK: Remove nums[idx] using pop_back() to restore previous state.
    5. EXCLUDE: Skip nums[idx] and recurse for next index without modifying currArray.
    6. Every leaf node represents one unique subset. Store all leaf nodes in ans. No duplicate
    subsets are generated because each element is used only once.
                                  [] (root)
                                idx = 0
                              /          \
                       INCLUDE 1        EXCLUDE 1   // include -> pop -> exclude which makes 2 child
    for every node [1]               [] idx = 1           idx = 1
                       /     \           /     \
                 INCLUDE 2  EXCLUDE 2  INCLUDE 2  EXCLUDE 2  // include -> pop -> exclude
                   [1,2]      [1]        [2]        []
                  idx = 2   idx = 2    idx = 2    idx = 2
                  /   \      /   \      /   \      /   \
              INC 3  EXC 3 INC 3 EXC 3 INC 3 EXC 3 INC 3 EXC 3
              /       \     /      \    /      \    /      \
          [1,2,3] [1,2] [1,3]  [1]  [2,3]  [2]  [3]     []
            idx=3   idx=3  idx=3 idx=3 idx=3 idx=3 idx=3 idx=3. // reached array size push the leaf
    nodes array ↓       ↓     ↓    ↓     ↓    ↓    ↓     ↓ STORE TC: O(n*2^n)
    ====================================END OF APPROACH=====================================
    */
    vector<vector<int>> ans;

    void backtrack(vector<int> nums, int idx, vector<int>& currArray) {
        if (idx == nums.size()) {
            ans.push_back(currArray);
            return;
        }

        // INCLUDE: Create left child by adding current element
        currArray.push_back(nums[idx]);
        backtrack(nums, idx + 1, currArray);  // 1st child

        currArray.pop_back();  // BACKTRACK: Undo inclusion before exploring other choice
        // EXCLUDE: Create right child without adding current element
        backtrack(nums, idx + 1, currArray);  // 2nd child of every node
    }

    vector<vector<int>> subsets(vector<int>& nums) {
        ans.clear();
        vector<int> currArray;
        backtrack(nums, 0, currArray);
        return ans;
    }
};