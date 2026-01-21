# 初始化变量 i #
i=0
# 初始化变量 sum #
sum=0
while i < 64:
    # 请计算每一个格子的麦子数，并将其赋值给 wheats 变量#
    wheats=pow(2,i)
    sum = sum + wheats
    i = i + 1

print("舍罕王应该给达依尔", sum, "粒麦子！")
