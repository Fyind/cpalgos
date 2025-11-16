#define lowbit(x) (x&-x)
#define add(x,k)  while(x<=n) sumv[x]+=k,x+=lowbit(x)
#define query(x,a) while(x) a+=sumv[x],x-=lowbit(x)

int sumv[maxn];
// 要定义好k
add(k,y);
// 查询: 要定义好l,r
l--; ansl = 0; ansr = 0;
query(l,ansl); query(r,ansr);
printf("%d\n", ansr-ansl);
