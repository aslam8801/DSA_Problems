class Solution {
public:
    vector<int> findNGE(vector<int> nums){
        int n = nums.size();
        vector<int> ans(n);
        stack<int> st;
        for(int i = n-1; i >= 0; i--){
            while(!st.empty() && nums[st.top()] <= nums[i]){
                st.pop();
            }

            ans[i] = st.empty() ? n : st.top();
            st.push(i);
        }
        return ans;
    }
    vector<int> findPGE(vector<int> nums){
        int n = nums.size();
        vector<int> ans(n);
        stack<int> st;
        for(int i = 0; i < n; i++){
            while(!st.empty() && nums[st.top()] < nums[i]){
                st.pop();
            }

            ans[i] = (st.empty() ? -1 : st.top());
            st.push(i);
        }
        return ans;
    }
    long long findMaxSum(vector<int> nums){
        vector<int> nge = findNGE(nums);
        vector<int> pge = findPGE(nums);
        long long total = 0;
        for(int i = 0; i < nums.size(); i++){
            long long left = i - pge[i];
            long long right = nge[i] - i;

            total = (total + (left*right*nums[i]));
        }
        return total;
    }
    vector<int> findNSE(vector<int> nums){
        int n = nums.size();
        vector<int> ans(n);
        stack<int> st;
        for(int i = n-1; i >= 0; i--){
            while(!st.empty() && nums[st.top()] >= nums[i]){
                st.pop();
            }
            ans[i] = (st.empty() ? n : st.top());
            st.push(i);
        }
        return ans;
    }
    vector<int> findPSE(vector<int> nums){
        int n = nums.size();
        vector<int> ans(n);
        stack<int> st;
        for(int i = 0; i < n; i++){
            while(!st.empty() && nums[st.top()] > nums[i]){
                st.pop();
            }
            ans[i] = (st.empty() ? -1 : st.top());
            st.push(i);
        }
        return ans;
    }
    long long findMinSum(vector<int> nums){
        vector<int> nse = findNSE(nums);
        vector<int> pse = findPSE(nums);
        long long total = 0;
        for(int i = 0; i < nums.size(); i++){
            long long left = i - pse[i];
            long long right = nse[i] - i ;
            total = (total + (left*right*nums[i]));
        }
        return total;
    }
    long long subArrayRanges(vector<int>& nums) {
        long long maxiM = findMaxSum(nums);
        long long miniM = findMinSum(nums);
        return maxiM - miniM;
    }
};