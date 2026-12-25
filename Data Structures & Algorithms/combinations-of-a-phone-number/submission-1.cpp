class Solution {
   public:
    /*
    =========================================APPROACH=======================================
    Input: digits = "23"
                      ""
                 /    |    \
                a     b     c
              / | \  / | \  / | \
             d  e  f d  e  f d  e  f
    Output: [ad, ae, af, bd, be, bf, cd, ce, cf]

    TC:O(4^N * N) Worst case: all digits have 3 but 7 or 9 -> 4^N combinations.
    SC:O(N) → recursion stack + current string.
    ====================================END OF APPROACH=====================================
    */
    vector<string> mp = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};

    void backtrack(string& digits, int idx, string& vec, vector<string>& ans) {
        if (idx == digits.size()) {
            ans.push_back(vec);
            return;
        }

        string letterArray = mp[digits[idx] - '0'];

        for (int i = 0; i < letterArray.size(); i++) {
            // STEP-1: do something aka choose
            vec.push_back(letterArray[i]);

            // STEP-2: Explore
            backtrack(digits, idx + 1, vec, ans);

            // STEP-3: revert step-1 and further explore
            vec.pop_back();
        }
    }

    vector<string> letterCombinations(string digits) {
        if(digits.size()==0) return {};
        vector<string> ans;
        string vec;
        backtrack(digits, 0, vec, ans);
        return ans;
    }
};