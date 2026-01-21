# import numpy as np
#
# X = np.array([[1, 2, 3],
#               [4, 5, 6]])
# print("X.shape:", X.shape)  # 输出: (3, 3)
import numpy as np


def L_i_vectorized(x, y, W):
    # 计算分数
    scores = W.dot(x)
    # 计算边际
    margins = np.maximum(0, scores - scores[y] + 1)
    # 将正确分类的边际设置为0
    margins[y] = 0
    # 计算损失
    loss_i = np.sum(margins)
    return loss_i


# 测试代码
if __name__ == "__main__":
    # 假定有3个类别和2个特征
    W = np.array([[1, 0],  # 类别0的权重
                  [0, 1],  # 类别1的权重
                  [1, 1]])  # 类别2的权重

    x = np.array([0.5, 1.0])  # 输入特征
    y = 1  # 真实标签（类别1）

    # 计算损失
    loss = L_i_vectorized(x, y, W)
    print("损失:", loss)  # 输出损失值