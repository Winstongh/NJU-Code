n = int(input("请输入一个正整数："))

while n > 0:
    if n%2==0:
        n/=2
    else:
        n=3*n+1
        # 按题目要求打印输出 #
        # 如果不能被 2 整除，应该写什么表达式？#
    if n == 1:
        break

