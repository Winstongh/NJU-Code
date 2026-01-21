//
// Created by chenwang on 24-11-15.
//
#include<bits/stdc++.h>
using namespace std;

int main()
{
    string a,b;
    int res=0;
    cin>>a>>b;
    for(int i=0;i<a.length();i++)
    {
        for(int j=1;j<b.length();j++)
        {
            if(a[i]==b[j]&&a[i+1]==b[j-1])
            {
                res++;
            }
        }
    }
    cout<<(1<<res)<<endl;
    return 0;
}
