class Solution {
public:
    int characterReplacement(string s, int k) {
       int n = s.size(); 
       int left = 0, maxLen = 0, maxF = 0; 
       vector<int> hash(26,0); 
       for(int right = 0; right < n; right++){
         hash[s[right] - 'A']++; 
         maxF = max(maxF, hash[s[right]-'A']); 
        while((right-left+1)-maxF > k){
            hash[s[left]-'A']--; 
            maxF = max(maxF, *max_element(hash.begin(),hash.end())); 
            left++; 
         }
         maxLen = max(maxLen, right-left+1); 
       }
       
       return maxLen; 
    }
};