#include <iostream>

using namespace std;

const int N = 1e5+10;

int n,m;
int a[N],b[N];
void insert(int l, int r, int c)
{
    b[l] += c;
    b[r+1] -= c;

}


int main()
{
    scanf("%d%d",&n,&m);
    
    for(int i = 1; i <= n ; ++i)scanf("%d",&a[i]);
    
    //构造差分数列
    for(int i = 1; i <= n ; ++i){
        insert(i,i,a[i]);        
    }
    
    while( m --)
    {
        int l ,r , c;
        scanf("%d%d%d",&l,&r,&c);
        insert(l,r,c);
    }
    
    //更新a数组
    for(int i = 1; i <= n ; ++i )
    {
        b[i] += b[i-1];
        cout << b[i] << ' ';
    }
    
    
    
    return 0;
}