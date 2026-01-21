# 请在此处填写一个正确的循环语句 #:
    sum = 0
    temp = i
    
    # 请在此处填写一个正确的循环语句 #:
        sum = sum + (temp % 10) ** 3
        temp //= 10
    
    if sum == i:
        print(i)