class Solution {
   public:
    /*
    =========================================APPROACH=======================================
    1. Each recursive call chooses either '(' or ')'.
    2. Generate strings until size == 2*n.
    3. Validate palindrome
    ex: (n = 3):
                             ""
                        /         \
                      "("         ")"  // either choose ( or )
                     /   \        /   \
                  "(("   "()"   ")("   "))"
                  / \     / \     / \    / \
               "(((" "(()" "()(" "())" ")((" "))( " ...
    TC: O(2^(2*n) * n) generate all strings + validate every leaf aka 2*n strings.
    SC: O(n) auxiliary.
    ====================================END OF APPROACH=====================================
    */
    bool isValidPalindrome(string& s) {
        int sum = 0;
        for (char& ch : s) {
            if (ch == '(')
                sum++;
            else
                sum--;

            if (sum < 0) return false;  // for cases like )( ==> sum = 0 but not palindrome
        }
        return sum == 0;
    }

    void backtrack(int n, string& s, vector<string>& ans) {
        if (s.size() == 2 * n) {
            if (isValidPalindrome(s)) {
                ans.push_back(s);
            }
            return;
        }

        // 2 way ==> 2 child for a node in normal backtracking we have
        // include and exclude here we have include -> insert "(" && exclude
        // -> insert ")"

        // A. CASE ( LEFT  → choose '('
        // step-1 do something
        s.push_back('(');
        // step-2 explore
        backtrack(n, s, ans);
        // step-3 revert step-1 & further explore
        s.pop_back();

        // B. CASE ) RIGHT → choose ')'
        // step-1 do something
        s.push_back(')');
        // step-2 explore
        backtrack(n, s, ans);
        // step-3 revert step-1 & further explore
        s.pop_back();
    }

    vector<string> generateParenthesis(int n) {
        string s = "";
        vector<string> ans;
        backtrack(n, s, ans);
        return ans;
    }
};