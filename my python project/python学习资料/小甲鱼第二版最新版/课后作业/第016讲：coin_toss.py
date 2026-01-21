import random

counts = int(input("请输入抛硬币的次数："))
i = 0
up=0
down=0
x=[0,0]
for i in range(1,99):
    x.append(0)
index=0
print(x[index])
print("开始抛硬币实验：")
while i < counts:
    if counts<100:
        break
    num = random.randint(1, 10)

    if num % 2:
        x[index]=1
        index+=1
        up+=1
        print("正面", end=" ")
    else:
        x[index] = 0
        index += 1
        down+=1
        print("反面", end=" ")
    i += 1
index_=0
temp=0
while index_<=index:
    if index_==0:
        continue
    if x[index_]==x[index_-1]:
        temp+=1
    else:
        temp=0
print()
print(temp)
print(up,down)
