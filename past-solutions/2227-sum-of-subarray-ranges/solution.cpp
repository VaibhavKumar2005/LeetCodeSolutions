class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        auto getSum = [&](bool isMax) -> long long {
            long long total = 0;
            stack<int> st; // stores indices

            // Iterate to n to flush remaining elements using a sentinel
            for (int i = 0; i <= n; ++i) {
                while (!st.empty() &&
                       (i == n ||(isMax ? nums[st.top()] < nums[i] : nums[st.top()] > nums[i]))) {
                    int mid = st.top();
                    st.pop();
                    long long left = mid - (st.empty() ? -1 : st.top());
                    long long right = i - mid;
                    total += 1LL * nums[mid] * left * right;
                }
                if (i < n) {
                    st.push(i);
                }
            }

            return total;
        };

        return getSum(true) - getSum(false);
    }
};
