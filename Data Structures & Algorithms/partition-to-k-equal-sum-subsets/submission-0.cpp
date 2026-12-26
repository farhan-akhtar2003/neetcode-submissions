class Solution {
   public:
    /*
    =========================================APPROACH=======================================
    1. Check if sum is divisible by k and n >= k.
    2. Calculate target = sum / k.
    3. Sort nums. If largest element > target → return false.
    4. Use vis array to track used elements.
    5. Choose unused element → explore next index → undo if recursion fails.
    6. When currSum == target → subset complete. Reset sum and idx, increment subsets cnt -> Re
    backtrack to start building next subset from start aka root node
    7. When subsets == k-1 → return true. Last subset automatically has target sum.

    nums = [1,2,2,3,3,4,5], target = 5

                             []
                        sum=0, subsets=0
                               |
                            Choose 1
                               |
                            sum=1
                               |
                            Choose 2
                               |
                            sum=3
                               |
                            Choose 2
                               |
                            sum=5
                               |
                        Subset complete
                        subsets=1, sum=0
                               |
                         Remaining [3,3,4,5]
                               |
                             FAILURE
                               |
                        BACKTRACK: Undo 2
                               |
                        Try other choices...
                               |
                        BACKTRACK: Undo 2
                               |
                            Choose 4
                               |
                            sum=5
                               |
                        Subset complete
                        subsets=1, sum=0
                               |
                        Choose 2 + 3
                               |
                            sum=5
                               |
                        Subset complete
                        subsets=2, sum=0
                               |
                        Choose 2 + 3
                               |
                            sum=5
                               |
                        Subset complete
                        subsets=3
                               |
                             SUCCESS
    Final subsets: [1,4], [2,3], [2,3], [5]
    TC: O(k^N) worst case
    SC: O(N) recursion + vis array
    ====================================END OF APPROACH=====================================
    */
    int n;

    bool backtrack(vector<int>& nums, int idx, int currSum, int target, vector<bool>& vis,
                   int subsets, int& k) {
        if (subsets == k - 1) return true;  // if there is k-1 subsets so by default k subsets are
        // there, after all its divisible by k or no of partitions already

        if (currSum == target) {  // target acheived for a subset sum
            subsets++;
            return backtrack(nums, 0, 0, target, vis, subsets,
                             k);  // Current subset complete -> Re backtrack to start building next
                                  // subset from index 0.
            // vis keeps used elements marked, so they won't be selected again and we will find
            // continuously new elements in subsets
        }

        for (int i = idx; i < n; i++) {
            if (vis[i] == true || currSum + nums[i] > target) continue;

            // STEP-1: Do something Choose
            vis[i] = true;
            currSum += nums[i];

            // STEP-2: Explore. // any case if it becomes true then return no need to further
            // recurse
            if (backtrack(nums, i + 1, currSum, target, vis, subsets, k)) return true;

            // STEP-3: Revert step-1 & further explore
            vis[i] = false;
            currSum -= nums[i];
        }

        return false;
    }

    bool canPartitionKSubsets(vector<int>& nums, int k) {
        n = nums.size();
        int sum = accumulate(nums.begin(), nums.end(), 0LL);
        if (sum % k != 0 || n < k) return false;
        int target = sum / k;

        sort(nums.begin(), nums.end());
        if (nums[n - 1] > target)
            return false;  //  If largest ele > target -> not possible to make subsets
        vector<bool> vis(n, false);
        return backtrack(nums, 0, 0, target, vis, 0, k);
    }
};