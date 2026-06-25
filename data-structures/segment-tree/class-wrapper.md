```cpp
template<typename T>
class SegTree {
	public:
    struct Node {
        int l, r;
        T val;
    };
    
    vector<Node> t;
    vector<T>* arr;
    
    void push_up(int u) {
      	int p1 = lt.val , p2 = rt.val;
      	if((*arr)[p1] <= (*arr)[p2]) root.val = p1;
      	else root.val = p2; 
    }
    
    void build(int u, int l, int r) {
        root.l = l;
        root.r = r;
        if (l == r) {
            root.val = l;
            return;
        }
        int mid = (l + r) >> 1;
        build(u<<1, l, mid);
        build(u<<1|1, mid+1, r);
        push_up(u);
    }
    
    void update(int u, int idx, const T& val) {
        if (root.l == root.r) {
            root.val = idx;
            (*arr)[idx] = val;  // 同步更新外部数组
            return;
        }
        int mid = (root.l + root.r) >> 1;
        if (idx <= mid) update(u<<1, idx, val);
        else update(u<<1|1, idx, val);
        push_up(u);
    }
    
    int query(int u, int l, int r) {
        if (l <= root.l && root.r <= r) {
            return root.val;
        }
        int mid = (root.l + root.r) >> 1;
        if (r <= mid) {
            return query(u<<1, l, r);
        } else if (l > mid) {
            return query(u<<1|1, l, r);
        } else {
            int left_res = query(u<<1, l, mid);
            int right_res = query(u<<1|1, mid+1, r);
            if ((*arr)[left_res] <= (*arr)[right_res])
                return left_res;
            else
                return right_res;
        }
    }

    // 构造函数：传入外部数组和数组大小
    SegTree(vector<T>& _arr, int n) {
        arr = &_arr;  // 保存外部数组的引用
        t.resize(4 * (n + 1));  // 确保足够空间
        build(1, 1, n);  // 假设数组下标从1开始
    }
};
 
```

