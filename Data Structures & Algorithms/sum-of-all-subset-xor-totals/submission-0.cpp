class Solution {
public:
/*
=========================================APPROACH=======================================
1. Start from index 0 with XOR = 0.
2. Include current element → XOR it with current XOR.
3. Exclude current element → retain current XOR.
4. At idx == n, add current XOR to answer.
                         (0,0) (idx, currentXor)
                       /       \
                  Include 1   Exclude 1
                    (1,1)       (1,0) idx=1
                   /    \       /    \
              Include  Exclude Include Exclude
                 3        3       3       3
                /          \     /         \
             (2,2)       (2,1) (2,3)      (2,0) idx=2
                |           |    |           |
              ans+=2      ans+=1 ans+=3    ans+=0
====================================END OF APPROACH=====================================
*/
    int ans = 0;

    void backtrack(vector<int> nums, int idx, int currentXor) {
        if (idx == nums.size()) {
            ans += currentXor;
            return;
        }

        // include that number
        backtrack(nums, idx + 1, currentXor ^ nums[idx]);

        // exclude => next index in array but dont do xorr of that number
        backtrack(nums, idx + 1, currentXor);
    }

    int subsetXORSum(vector<int>& nums) {
        backtrack(nums, 0, 0);
        return ans;
    }
};