# 导入随机模块 #
import  random
# 接收用户输入并将数值赋值给 counts 变量 #
counts=int(input())
i = 0

print("开始抛硬币实验：")
while i < counts:
    num=random.randint(1,10)
    if num % 2:
        print("正",end=" ")
    else:
        print("反",end=" ")
    i = i + 1
