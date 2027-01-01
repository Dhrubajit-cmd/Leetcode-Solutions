class Solution {
public:
    string minWindow(string s, string t) {
        int n = s.size();
        int m = t.size();
        vector<int> hash(256,0); 
        for(int i = 0; i < m; i++){
            hash[t[i]]++; 
        }

        int left = 0, minLen = INT_MAX, sIdx = -1; 
        int cnt = 0; 
        for(int right = 0; right < n; right++){
            if(hash[s[right]] > 0){
                cnt++; 
            }
            hash[s[right]]--; 
            while(cnt == m){
                if(right-left+1 < minLen){
                    minLen = right - left + 1; 
                    sIdx = left; 
                }

                hash[s[left]]++; 
                if(hash[s[left]] > 0){
                    cnt--; 
                }
                left++; 
            }
        }

        return sIdx == -1 ? "":s.substr(sIdx,minLen); 
    }
};