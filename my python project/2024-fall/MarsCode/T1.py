# def solution(x, y):
#     # Edit your code here
#     count=0
#     for num in range(x,y+1):
#         if 0<=num<10:
#             count+=1
#             continue
#         k=num%10
#         while num!=0:
#             num=int(num/10)
#             if num%10!=k:
#                 break
#         if num==0:
#             count+=1
#     return count
#
#
# if __name__ == "__main__":
#     # Add your test cases here
#
#     print(solution(1, 10) == 9)
#     print(solution(2, 22) == 10)
