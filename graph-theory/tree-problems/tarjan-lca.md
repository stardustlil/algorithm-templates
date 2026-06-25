# Tarjan算法求解LCA问题

```cpp
void tarjan(int u , int f)
{   
    vis[u] = 1;
    for(int v : g[u])
    {
        if(v != f)
        {
            tarjan(v , u);
            fa[v] = u;
        }
    }
    for(auto &[x , y] : q[u])
    {
        if(!vis[x]) continue;
        ans[y] = find(x);
    }
}

```

