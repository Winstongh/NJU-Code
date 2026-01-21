import numpy as np
import matplotlib.pyplot as plt


#这里假设lambda为0.1
def linear_regression_gd(X, y, learning_rate=0.1, n_iterations=1000, lambd=0.1,regularization_type='l1'):
    m = len(y)
    w = np.random.randn(1)
    b = np.random.randn(1)

    for i in range(n_iterations):
        y_pred = w * X + b
        error = y_pred - y

        # 计算梯度
        dw = (2 / m) * np.sum(error * X)
        db = (2 / m) * np.sum(error)

        if regularization_type=='l1':
            dw += lambd * np.sign(w)  # L1正则化
        elif regularization_type=='l2':
            dw += 2 * lambd * w  # L2正则化

        # 更新参数
        w -= learning_rate * dw
        b -= learning_rate * db

        if i % 100 == 0:
            loss = np.mean(error ** 2)
            if regularization_type == 'l1':
                loss += lambd * np.sum(np.abs(w))  # L1正则化损失
            elif regularization_type == 'l2':
                loss += lambd * np.sum(w ** 2)  # L2正则化损失
            print(f"Iteration {i}: Loss={loss:.4f}")
    return w, b