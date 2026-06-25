#include <iostream>

using namespace std;

const int N = 1e5+10;

int n;
int a[N];int s[N];
//重点check函数判断重复



int main()
{
    cin >> n;
    
    for(int i = 0; i < n; ++i) scanf("%d",&a[i]);
    
    int res = 0;
    for(int i = 0, j = 0; i < n; i++)
    {
       s[a[i]] ++;  //频率数组
        while(s[a[i]] > 1)
       {
            s[a[j]] --;
            j ++;
        }
       res = max(res, i - j +1);
    }
    printf("%d",res);
    
    return  0;
}