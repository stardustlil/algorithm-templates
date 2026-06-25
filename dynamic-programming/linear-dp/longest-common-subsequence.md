```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 200;

int dp[N][N];

char s1[N] , s2[N];

int main()
{
    cin >> s1+1 >> s2 + 1;
    int len1 = strlen(s1+1);
    int len2 = strlen(s2+1);
    
    for(int i = 1; i <= len1; i ++)
        for(int j = 1; j <= len2; j ++)
        {
            if(s1[i] == s2[j]) dp[i][j] = dp[i-1][j-1] + 1;
            else dp[i][j] = max(dp[i-1][j] , dp[i][j-1]);
        }
    
    cout << dp[len1][len2] << endl;
    
    
    return 0;
}




```

