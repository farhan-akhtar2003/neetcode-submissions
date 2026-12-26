class Solution {
   public:
    /*
    =========================================APPROACH=======================================
    1. Check if perimeter is divisible by 4 and n >= 4.
    2. Calculate target side sum = perimeter / 4.
    3. Use backtracking to build 4 sides, each with sum = target.
    4. Use vis array to track used matchsticks.
    5. Choose an unused stick → explore next index → undo choice if it fails.
    6. When currSum == side → side complete. Reset sum and idx, increment no of subsets.
    7. When subsets == 3 → 3 sides complete → remaining sticks form 4th side.
                             []
                        currSum=0, subsets=0
                             |
                        Choose 1 (idx 0)
                             |
                          currSum=1
                             |
                        Choose 1 (idx 1)
                             |
                          currSum=2
                             |
                       SIDE 1 COMPLETE ==> subsets++ => subsets = 1
                    subsets=1, currSum=0
                             |
                        Choose 2 (idx 2)
                             |
                          currSum=2
                             |
                       SIDE 2 COMPLETE ==> subsets++ => subsets = 2
                    subsets=2, currSum=0
                             |
                        Choose 2 (idx 3)
                             |
                          currSum=2
                             |
                       SIDE 3 COMPLETE ==> subsets++ => subsets=3
                             |
                          SUCCESS
    TC: O(4^N) worst case
    SC: O(N) recursion + vis array
    ====================================END OF APPROACH=====================================
    */
    int n;

    bool backtrack(vector<int>& matchsticks, int idx, int currSum, int side, vector<bool>& vis,
                   int subsets) {
        if (subsets == 4 - 1)
            return true;  // if there is n-1 subsets so by default n subsets are there after all its
                          // divisible by 4 or no of partitions already

        if (currSum == side) {  // target acheived for a subset sum
            subsets++;
            return backtrack(matchsticks, 0, 0, side, vis, subsets);
        }

        for (int i = idx; i < n; i++) {
            if (vis[i] == true || currSum + matchsticks[i] > side) continue;

            // STEP-1: Do something Choose
            vis[i] = true;
            currSum += matchsticks[i];

            // STEP-2: Explore. // any case if it becomes true then return no need to further
            // recurse
            if (backtrack(matchsticks, i + 1, currSum, side, vis, subsets)) return true;

            // STEP-3: Revert step-1 & further explore
            vis[i] = false;
            currSum -= matchsticks[i];
        }

        return false;
    }

    bool makesquare(vector<int>& matchsticks) {
        n = matchsticks.size();
        int perimeter = accumulate(matchsticks.begin(), matchsticks.end(), 0LL);
        if (perimeter % 4 != 0 || n < 4) return false;
        int side = perimeter / 4;

        sort(matchsticks.begin(), matchsticks.end());
        if (matchsticks[n - 1] > side) return false;  //  If largest stick > target -> not possible
        vector<bool> vis(n, false);
        return backtrack(matchsticks, 0, 0, side, vis, 0);
    }
};