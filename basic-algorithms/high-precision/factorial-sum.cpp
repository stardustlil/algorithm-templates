#include <iostream>
#include <vector>
using namespace std;
void multi(vector<int> &result,int x){
	int carry = 0;
	for(int i=0;i <result.size(); i++){
		int temp = result[i] * x + carry;  // 计算当前位的乘积，加上之前的进位
		result[i] = temp%10;
		carry = temp/10;
	}
	//处理剩余的进位
	while(carry){
		result.push_back(carry%10);
		carry = carry /10;
	}
}

//sum1,sum2相加存入sum1中
void high_plus(vector<int> &sum1, vector<int> &sum2){
	//数组对齐
	while(sum1.size() < sum2.size()){sum1.push_back(0);}
	while(sum1.size() > sum2.size()){sum2.push_back(0);}
	int carry = 0;
	for(int i = 0; i< sum1.size(); i++){
		int temp = sum1[i] + sum2[i] + carry;
		sum1[i] = temp%10;
		carry = temp/10;
	}	
	if(carry){
		sum1.push_back(carry);
	}
}
//计算阶乘之和
void factorialSum(int n){
	vector<int> sum = {0};//表示阶乘之和
	vector<int> mul = {1};
	for(int i = 1 ; i <= n ; i++){
		multi(mul,i);
		high_plus(sum,mul);
	}
	for(int i = sum.size()-1; i >=0 ; i--){
		cout << sum[i];
	}
	
}
int main()
{	
	int n;
	cin >> n;
	factorialSum(n);
    return 0;
}