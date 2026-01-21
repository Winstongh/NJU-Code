x = int(input("请输入一个正整数："))

if # 当x小于0的情况 # or # 当x不是0，且x的最后一位为0的情况 #:
    print("不是回文数。")
else:
    revertedNumber = 0
    # 请在此处填写一个正确的循环语句 #:
        revertedNumber = revertedNumber * 10 + x % 10
        x //= 10

    if x == revertedNumber or x == revertedNumber // 10:
        print("是回文数。")
    else:
        print("不是回文数。")