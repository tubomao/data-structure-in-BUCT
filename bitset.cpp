#include<iostream>
#include<cstring>
#include<vector>
#include<bitset>

using namespace std;

const int N=2010;

int main()
{
  int n,m;
  scanf("%d%d",&n,&m);
  vector<vector<int>> a(n,vector<int>(m));
  for(int i=0 ; i<n ; i++)
  {
    for(int j=0 ; j<m ; j++)
    {
      scanf("%d",&a[i][j]);
    }
  }
  vector<bitset<N>> bt(n);//存储每列上哪一行有值
  vector<bitset<N>> bs(1000);//存储行上每列的相同值
  
  for(int i=0 ; i<m ; i++)
  {
    for(int j=0 ; j<n ; j++)
    {
      bs[a[j][i]].set(j);//对于i列，与a[j][i]的相等的行的位表示
    }
    for(int j=0 ; j<n ; j++)
    {
      bt[j]^=bs[a[j][i]];//bt[j]表示，逐列累加的（奇偶累积转换），与j 行a[[j][i]相等元素为奇数的行数的位表示//
    }
    for(int j=0 ; j<n ; j++)
    {
      bs[a[j][i]].reset(j);//清空
    }
  }
  long long ans=0;
  if(m&1)//如果m为奇数，则自己与自己得到的贡献为n
  {
    ans-=n;
  }
  for(int i=0 ; i<n ; i++)
  {
    ans+=bt[i].count();//每个行对应的行数
  }
  printf("%lld\n",ans/2);
  
  return 0;
}