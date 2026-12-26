
class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<int> toggle(101, 0);
        
        for (int x : bulbs) {
            toggle[x] ^= 1;
        }
        
        vector<int> ans;
        
        for (int i = 1; i <= 100; i++) {
            if (toggle[i] == 1) {
                ans.push_back(i);
            }
        }
        
        return ans;
    }
};
