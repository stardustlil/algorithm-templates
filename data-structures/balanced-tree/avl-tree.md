```cpp
#include <bits/stdc++.h>
using namespace std;

struct node{
	int key , height , count , size;
	node* left , *right;
	node(int k) : key(k) , height(1) , count(1) , size(1) , left(nullptr) , right(nullptr){}
};

struct AVLTree{
	node *root = nullptr;
	int height(node* p) {return p ? p->height : 0;}
	int size(node* p) {return p ? p->size : 0;}
	
	//更新当前节点信息
	void update(node* p){
		if(!p) return;
		p->size = size(p->left) + size(p->right) + p->count;
		p->height = max(height(p->left) , height(p->right)) + 1;
	}
	
	//左旋
	node* leftRotate(node *p){
		node *u = p->right;
		p->right = u ->left;
		u->left = p;
		update(p);
		update(u);
		return u;
	}
	//右旋
	node* rightRotate(node *p){
		node *u = p->left;
		p->left = u->right;
		u->right = p;
		update(p);
		update(u);
		return u;
	}
	//检查是否满足平衡条件
	node* check(node *p){
		if(!p) return p;
		int lh = height(p->left) , rh = height(p->right);
		if(lh - rh > 1){
			if(height(p->left->left) >= height(p->left->right))
				p = rightRotate(p);
			else{
				p->left = leftRotate(p->left);
				p = rightRotate(p);
			}
		}else if(rh - lh > 1){
			if(height(p->right->right) >= height(p->right->left))
				p = leftRotate(p); 
			else{
				p->right = rightRotate(p->right);
				p = leftRotate(p);
			}
		}
		return p;
	}
	
	//插入操作
	node* insert(node *p , int val){
		if(!p) return new node(val);
		if(val == p->key) p->count++;
		else if(val < p->key) p->left = insert(p->left , val);
		else p->right =  insert(p->right , val);
		update(p);
		return check(p);
	}
	
	//删除操作
	node* remove(node *p , int val){
		if(!p) return nullptr;
		if(val < p->key) p->left = remove(p->left , val);
		else if(val > p->key) p->right = remove(p->right , val);
		else{
			if(p->count > 1) p->count --;
			else{
				node *d = p;
				if(!p->left){
					p = p->right;
					delete(d);
					return p;
				}
				else if(!p->right){
					p = p->left;
					delete(d);
					return p;
				}
				else{
					node* r = p->right;
					while(r->left) r = r->left;
					p->key = r ->key;	
					p->count = r->count;
					r->count = 1;
					p->right = remove(p->right, p->key);
				}
			}
		}
		update(p);
		return check(p);
	}
	
	//统计以p为根的子树中严格小于val的节点个数
	int small(node *p , int val){
		if(!p) return 0;
		if(p->key >= val) return small(p->left , val);
		return (size(p->left) + p->count + small(p->right , val)); 
	}
	
	//查询子树第k小的值
	int kth(node *p , int k){
		if(!p) return -1;
		if(size(p->left) >= k) return kth(p->left , k);
		else if(size(p->left) + p->count < k) return kth(p->right , k - size(p->left) - p->count); 	
		return p->key;
	}
	
	//查询严格小于val的最大值(前驱)
	int pre(node *p , int val){
		if(!p) return INT_MIN;
		if(p->key >= val) return pre(p->left , val);
		return max(p->key , pre(p->right , val));
	}
	
	//查询严格大于val的最小值(后继)
	int post(node *p , int val){
		if(!p) return INT_MAX;
		if(p->key <= val) return post(p->right , val);
		else return min(p->key , post(p->left , val));
	}
	
	
	//对外接口
	void add(int val){root = insert(root ,val);}
	void erase(int val){root = remove(root ,val);}
	int rank(int x) { return small(root, x) + 1; }
	int kth(int k) { return kth(root, k); }
    int pre(int x) { return pre(root, x); }
    int post(int x) { return post(root, x); }
};



void solve(){
	AVLTree tree;
	int n , op, x;
	cin >> n;
	while(n --){
		cin >> op >> x;
        if (op == 1) tree.add(x);
        else if (op == 2) tree.erase(x);
        else if (op == 3) cout << tree.rank(x) << "\n";
        else if (op == 4) cout << tree.kth(x) << "\n";
        else if (op == 5) cout << tree.pre(x) << "\n";
        else cout << tree.post(x) << "\n";	
	}
	
}


int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	solve();
	return 0;
}
```

