class Solution {
public:
    string replaceDigits(string s) {
        int n = s.size();
        for(int i = 1; i < n; i += 2){
            char ch = s[i-1];
            int shift = s[i] - '0';
            char ans = (char)(ch + shift);
            s[i] = ans;
        }
        return s;
    }
};