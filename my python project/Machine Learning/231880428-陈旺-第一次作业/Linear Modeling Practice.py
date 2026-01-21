import numpy as np
import matplotlib.pyplot as plt


def generate_linear_data(n_samples=100):
    np.random.seed(42)
    X = 2 * np.random.rand(n_samples, 1)
    y = 4 + 3 * X + np.random.randn(n_samples, 1) * 0.5
    return X, y


def linear_regression_gd(X, y, learning_rate=0.1, n_iterations=1000):
    m = len(y)
    w = np.random.randn(1)
    b = np.random.randn(1)

    for i in range(n_iterations):
        y_pred = w * X + b
        error = y_pred - y

        # 计算梯度
        dw = (2 / m) * np.sum(error * X)
        db = (2 / m) * np.sum(error)

        # 更新参数
        w -= learning_rate * dw
        b -= learning_rate * db

        if i % 100 == 0:
            loss = np.mean(error ** 2)
            print(f"Iteration {i}: Loss={loss:.4f}")
    return w, b

def linear_regression_closed_form(X, y):
    X_b = np.c_[np.ones((len(X), 1)), X]  # 添加偏置项
    theta_best = np.linalg.inv(X_b.T.dot(X_b)).dot(X_b.T).dot(y)  # 计算闭式解
    print(theta_best)
    return theta_best[1], theta_best[0]  # 返回 w 和 b

def linear_regression_task():
    X, y = generate_linear_data()  # 生成线性数据

    # 使用梯度下降法求解
    w_gd, b_gd = linear_regression_gd(X, y)
    print("梯度下降法 - 学习到的参数：w =", w_gd[0], "b =", b_gd)

    # 使用闭式解求解
    w_cf, b_cf = linear_regression_closed_form(X, y)
    print("闭式解法 - 学习到的参数：w =", w_cf, "b =", b_cf)

    # 绘图
    plt.scatter(X, y, label='data point')
    plt.plot(X, w_gd * X + b_gd, color='red', linestyle='dashed', label='gradient descent')
    plt.plot(X, w_cf * X + b_cf, color='blue', label='closed form')
    plt.xlabel("X")
    plt.legend()
    plt.title("线性回归")
    plt.show()

print("运行线性回归任务...")
linear_regression_task()
