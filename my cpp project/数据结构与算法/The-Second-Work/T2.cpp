#include <iostream>
#include <algorithm>

#define lson (x << 1)//左儿子
#define rson (x << 1 | 1)//右儿子

using namespace std;

const int MAXN = 1e6 + 10;
typedef long long ll;

int n, cnt = 0;
ll x1,y1, x2, y2;
ll X[MAXN << 1];//存储所有矩形的x坐标

//扫描线
struct ScanLine{
    ll l,r;
    ll h;
    int mark;//1表示上边，-1表示下边
    bool operator < (const ScanLine &sl) const {
        return h < sl.h;
    }
}line[MAXN<<1];

struct SegTree{
    int l,r,sum;
    ll len;
}tree[MAXN << 2];

void buildTree(int x,int l,int r){
    tree[x].l=l;
    tree[x].r=r;
    tree[x].sum=0;
    tree[x].len=0;
    if(l==r)return;
    int mid = (l + r) >> 1;
    buildTree(lson, l, mid);
    buildTree(rson, mid + 1, r);
}

void pushup(int x){
    int l = tree[x].l, r = tree[x].r;
    if(tree[x].sum  )
        tree[x].len = X[r + 1] - X[l];
    else
        tree[x].len = tree[lson].len + tree[rson].len;
}

void editTree(int x, ll L, ll R, int c){
    int l = tree[x].l, r = tree[x].r;
    if(X[r + 1] <= L || R <= X[l])
        return;
    if(L <= X[l] && X[r + 1] <= R) {
        tree[x].sum += c;
        pushup(x);
        return;
    }
    editTree(lson, L, R, c);
    editTree(rson, L, R, c);
    pushup(x);
}

int main(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>x1>>y1>>x2>>y2;
        X[2*i-1]=x1;
        X[2*i]=x2;
        line[2 * i - 1] = (ScanLine) {x1, x2, y1, 1};
        line[2 * i] = (ScanLine) {x1, x2, y2, -1};
    }

    sort(line + 1, line + n*2 + 1);//把line根据高度排序
    sort(X + 1, X + n*2 + 1);//排序x坐标

    int tot= unique (X+1,X+n*2+1)-X-1;
    buildTree(1, 1, tot - 1);//建树

    ll res=0;
    for(int i=1;i<n*2;i++){
        editTree(1, line[i].l, line[i].r, line[i].mark);
        res += tree[1].len * (line[i + 1].h - line[i].h);
    }
    cout<<res;
    return 0;
}