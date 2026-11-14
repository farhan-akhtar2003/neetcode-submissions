class Solution {
   public:
/*
=========================================APPROACH=======================================
1. Find pivot (minimum element index) using modified binary search.
2. Skip duplicate elements from both boundaries to reduce ambiguity.
3. If nums[mid] > nums[h], minimum lies in right half → l = mid + 1.
4. Otherwise, minimum lies in left half or at mid → h = mid.
5. Once pivot is found, both subarrays [0, pivot-1] and [pivot, n-1] are sorted.
6. Apply normal binary search on both halves to find target.
7. Return true if target exists, otherwise false.
TC: Average O(logN), Worst O(N) due to duplicates.
SC: O(1).
====================================END OF APPROACH=====================================
*/

    int findPivot(vector<int>& nums) {
        int l = 0, h = nums.size() - 1;

        // skip duplicates from left to right so that we can find that pivot aka min from where monotnic 2 sorted rotated subarrays is there.
        while (l < h) {
            while (l < h && nums[l] == nums[l + 1]) l++;
            while (l < h && nums[h] == nums[h - 1]) h--;
            int mid = l + (h - l) / 2;

            if (nums[mid] > nums[h]) {
                l = mid + 1;
            } else
                h = mid;  // possible pivot Minimum element may lies at mid or in left half.
        }

        return h; // return idx of min ele aka pivot
    }

    bool binarySearch(int l, int h, vector<int>& nums, int target) {
        while (l <= h) {
            int mid = l + (h - l) / 2;

            if (nums[mid] == target) return true;
            if (nums[mid] < target)
                l = mid + 1;
            else
                h = mid - 1;
        }
        return false;
    }

    bool search(vector<int>& nums, int target) {
        int n = nums.size();

        int pivot = findPivot(nums);

        bool present = binarySearch(0, pivot - 1, nums, target);
        if (!present) present = binarySearch(pivot, n - 1, nums, target);
        return present;
    }
};
