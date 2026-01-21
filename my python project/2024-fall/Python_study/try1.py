# print("100 + 200 =", 100 + 200)
# name = input("enter your name:")
# print("your name:", name)
# print(r"\\\\")
# print("\\\t\\")
# print('''line1\n
# 123
# line3''')
# print(not True)
# n = 123
# f = 456.789
# s1 = 'Hello, world'
# s2 = 'Hello, \'Adam\''
# s3 = r'Hello, "Bart"'
# s4 = r'''Hello,
# Bob!'''
# print(s4+"\n"+s2)
# s1 = 72
# s2 = 85
# r = (s2-s1)/s1
# print(f'小明成绩提升了{r:.1f}%')
# print('小明成绩提升了{:.1f}%'.format(r))
# L = [
#     ['Apple', 'Google', 'Microsoft'],
#     ['Java', 'Python', 'Ruby', 'PHP'],
#     ['Adam', 'Bart', 'Bob']
# ]
#
# # 打印Apple:
# print(L[0][0])
# # 打印Python:
# print(L[1][1])
# # 打印Bob:
# print(L[2][2])
# height = 1.75
# weight = 80.5
#
#
#
# b=input()
# bmi=float(b)
# match bmi:
#     case x if x<18.5:
#         print("过轻")
#     case x if x>18.5:
#         print("over")
#     case _:
#         print("18.5")
# sum = 0
# for x in range(101):
#     sum = sum + x
# print(sum)
# L = ['Bart', 'Lisa', 'Adam']
# for name in L:
#     print(f"hello,{name}")
import pandas as pd
filePath = "D:\\Python_study\\titanic.csv"

df = pd.read_csv(filePath)

# 查看数据的前几行
print(df.head())