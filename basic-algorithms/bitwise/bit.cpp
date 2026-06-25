//几种常用的位运算操作

/* 
1.求整数n的二进制表示中的第k位数字
例如(n = 15 , 二进制：1111)

步骤：1.把第k位移到个位  n>> k
      2.看个位是几。     n & 1; 
 */
 
int k_bit(int n)
{
    return n >> k & 1
}

/*
    返回最低位1;
*/
int low_bit(int n)
{
    return n & -n;
}
 
 

