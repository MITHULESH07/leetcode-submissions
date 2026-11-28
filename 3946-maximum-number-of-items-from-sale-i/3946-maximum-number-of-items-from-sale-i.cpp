class Solution {
public:
    int dp[1001][1501];
    int n;
    int rec(vector<vector<int>>&items,vector<int>&freeCopies,int i,int budget){
        if(budget == 0 || i == n)return 0;

        if(dp[i][budget] != -1)return dp[i][budget];

        int skip = rec(items,freeCopies,i+1,budget);
        
        if(budget < items[i][1])return skip;
        
        int stay = 0, takeMove = 0;
        
        stay = 1 + rec(items,freeCopies,i,budget-items[i][1]);
        takeMove = 1 + freeCopies[i] + rec(items,freeCopies,i+1,budget-items[i][1]);
        
        return dp[i][budget] =max(skip, max(stay, takeMove));
    }
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        this->n = items.size();
        memset(dp,-1,sizeof(dp));
        vector<int>freeCopies(n,0);
        for(int i = 0 ; i < n; i++){
            for(int j = 0; j < n; j++){
                if(i != j && (items[j][0]%items[i][0] == 0)){
                    freeCopies[i]++;
                }
            }
        }
        return rec(items,freeCopies,0,budget);
    }
};