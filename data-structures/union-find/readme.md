# 并查集



```cpp
int find(int x)
{
    if(fa[x] != x) fa[x] = find[fa[x]];
    return fa[x];
}

void unionSet(int x, int y)
{
    fa[find(x)] = find(y);
}


```

​	

## 结构体封装并查集

```cpp
struct dsu
{
    vector<int>fa;
    dsu(int n)
    {
        fa.resize(n);
        iota(fa.begin() , fa.end(), 0);
    };
    
    int find(int x)
    {
        if(fa[x] == x) return x;
        return x = find(fa[x]); 
    }
    
    bool same(int x , int y)
    {
        return find(x) == find(y);
    }

    void merge(int x, int y)
    {
        int r1 = find(x);
        int r2 = find(y);
        fa[r2] = r1;
    }
};
```

