import sys
sys.setrecursionlimit(3600)#设置递归深度


def fib(n):
    if n==1 or n==2:
        data[n]=1
        return data[n]
    if data[n]!=0:
        return data[n]
    data[n]=fib(n-1)+fib(n-2)
    return data[n]
data=[0]*3000
print(fib(300))