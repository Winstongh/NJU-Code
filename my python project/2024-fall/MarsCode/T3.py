# def solution(x_position, y_position):
#     distance = abs(x_position - y_position)
#     res=distance
#     for i in range(2,distance):
#         step2=(distance-i*(i+1))/i
#         if(step2<0):
#             return res
#         res=min(res,2*i+step2)
#
#     return res
#
# if __name__ == "__main__":
#     #  You can add more test cases here
#     print(solution(12, 6) == 4 )
#     print(solution(34, 45) == 6)
#     print(solution(50, 30) == 8)
import bisect
# def solution(A):
#     # Edit your code here
#     n=len(A)-1
#     count=0
#     for num in A:
#         n1=0
#         for k in A:
#             if k<=num:
#                 n1+=1
#         n1-=1
#         n2=n-n1
#         if n1>=n2:
#             count+=1
#     return count
#
#
# if __name__ == "__main__":
#     # Add your test cases here
#     print(solution([100, 100, 100]) == 3)
#     print(solution([2, 1, 3]) == 2)
#     print(solution([30, 1, 30, 30]) == 3)
#     print(solution([19, 27, 73, 55, 88]) == 3)
#     print(solution([19, 27, 73, 55, 88, 88, 2, 17, 22]) == 5)
# def solution(n: int, a: list) -> int:
#     steps = 0
#     for num in a:
#         s=str(num)
#         l=list(s)
#         l = [x for x in l if x != '0']
#         steps+=len(l)
#     return steps
#
# if __name__ == '__main__':
#     print(solution(5, [10, 13, 22, 100, 30]) == 7)
#     print(solution(3, [5, 50, 505]) == 4)
#     print(solution(4, [1000, 1, 10, 100]) == 4)
def calculate_gcd(a, b):
    while b != 1:
        a, b = b, a % b
    return a
def solution(n: int, k: int) -> int:
    count=1
    t=k
    l=[t]
    while count<=n:
        t+=1
        if t/k==0:
            if calculate_gcd(t,l[-1])==k:
                l.append(t)
                count+=1
    return sum(l)


if __name__ == '__main__':
    print(solution(n = 3, k = 1) == 6)
    print(solution(n = 2, k = 2) == 6)
    print(solution(n = 4, k = 3) == 30)