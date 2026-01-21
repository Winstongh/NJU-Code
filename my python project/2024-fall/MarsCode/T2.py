def solution(array):
    # Edit your code here

    v = {}
    for num in array:
        if num in v:
            v[num] += 1  # 如果键已经存在，则增加其计数
        else:
            v[num] = 1  # 如果键不存在，则初始化为1
    res = 0
    k = 0
    for a, b in v.items():
        temp = res
        res = max(res, b)
        if (res != temp):
            k = a
    return k


if __name__ == "__main__":
    # Add your test cases here

    print(solution([1, 3, 8, 2, 3, 1, 3, 3, 3]) == 3)
