#include<bits/stdc++.h>

using namespace std;

int r,c;
int n;

struct node{
    int x;
    int y;
};

bool cmp(node a,node b){
    if(a.x==b.x)return a.y<b.y;
    else return a.x<b.x;
}

 bool isOutside(int sx,int sy,int dx,int dy){
    if(sx+2*dx>r||sy+2*dy>c||sx+2*dx<1||sy+2*dy<1)return true;
    return false;
}

bool isMayMax(int sx,int sy,int dx,int dy,int res){
    if(sx+res*dx>r||sy+res*dy>c||sx+res*dx<1||sy+res*dy<1)return false;
    return true;
}

node rec[5003];

int main() {
    int res=2;
    int sx,sy,nx,ny,dx,dy;
    int tx,ty;//temp
    int index=1;

    cin>>r>>c;
    cin>>n;
    vector<vector<bool>> map(5003, vector<bool>(5003, true));
    for(int i=1;i<=n;i++){
        int row,col;
        cin>>row>>col;
        rec[index].x=row;
        rec[index].y=col;
        index++;
        map[row][col]=0;
    }

    sort(rec+1,rec+n,cmp);//排序好踩踏点

    for(int i=1;i<n;i++){
        sx=rec[i].x;
        sy=rec[i].y;
        for(int j=i+1;j<=n;j++){
            int tRes=2;
            nx=rec[j].x;
            ny=rec[j].y;
            dx=nx-sx;
            dy=ny-sy;
            if( isOutside (sx,sy,dx,dy))continue;
            if( !isMayMax (sx,sy,dx,dy,res))continue;
            if(sx-dx>=1&&sy-dy>=1&&sx-dx<=r&&sy-dy<=c)continue;
            tx=nx+dx;
            ty=ny+dy;
            bool flag=false;
            while(!map[tx][ty]){
                tRes++;
                tx+=dx;
                ty+=dy;
                if(tx>r||ty>c||tx<1||ty<1){
                    flag=true;
                    break;
                }
            }
            if(tRes>2&&flag){
                res=max(res,tRes);
            }
        }
    }
    if(res==2)res=0;
    cout<<res;
    return 0;
}
