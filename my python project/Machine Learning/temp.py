# # #
# # # # 加载鸢尾花数据集
# # # from sklearn.metrics import accuracy_score
# # # from sklearn.tree import DecisionTreeClassifier
# # # from sklearn.datasets import load_iris
# # # from sklearn.model_selection import train_test_split
# # # iris = load_iris()
# # # train_x, test_x, train_y, test_y = train_test_split(iris.data, iris.target, test_size=0.2)
# # # my_clf=DecisionTreeClassifier()
# # # my_clf.fit(train_x,train_y)
# # # accuracy=accuracy_score(test_y,my_clf.predict(test_x))
# # # print(f" {accuracy:.4f}")
# # import numpy as np
# # # a=[]
# # # b=1
# # # a.append(b)
# # # print(a)
# # # b=2
# # # print(a)
# # # import numpy as np
# # #
# # # # 假设有 3 个基础学习器对 4 个样本进行预测
# # # predictions = np.array([
# # #     [0, 1, 0, 1],
# # #     [1, 1, 0, 0],
# # #     [0, 1, 1, 1]
# # # ])
# # #
# # # final_pred = np.apply_along_axis(
# # #     lambda x: np.bincount(x).argmax(),
# # #     axis=0,
# # #     arr=predictions.astype(int)
# # # )
# # #
# # # print("各基础学习器的预测结果：")
# # # print(predictions)
# # # print("最终预测结果：")
# # # print(final_pred)
# # # 标准的 AdaBoosting 算法只支持二分类，请查阅相关文档资料，实现一个支持对 iris 数据集进行三分类的 AdaBoosting 变体算法。
# #
# # import numpy as np
# # from sklearn.base import clone
# # from sklearn.datasets import load_iris
# # from sklearn.tree import DecisionTreeClassifier
# # from sklearn.metrics import accuracy_score
# # from sklearn.model_selection import train_test_split
# # from sklearn.preprocessing import LabelEncoder
# #
# #
# # class MySAMMEAdaBoost:
# #     def __init__(self, y, base_learner, n_learners=50):
# #         self.learners = [clone(base_learner) for _ in range(n_learners)]
# #         self.weak_classifiers = []
# #         self.classes = len(np.unique(y))
# #
# #     def fit(self, X, y):
# #         sample_weights = np.ones_like(y) / len(y)
# #         for clf in self.learners:
# #             clf.fit(X, y, sample_weight=sample_weights)
# #             y_pred = clf.predict(X)
# #
# #             incorrect = np.sum(sample_weights * (y != y_pred))
# #             error_rate = incorrect / np.sum(sample_weights)
# #
# #             if error_rate > 1 - 1 / self.classes:
# #                 continue
# #             elif error_rate == 0:
# #                 alpha = 1.0
# #             else:
# #                 alpha = np.log((1.0 - error_rate) / error_rate) + np.log(self.classes - 1)
# #             self.weak_classifiers.append((clf, alpha))
# #             sample_weights *= np.exp(-alpha * y * y_pred)
# #             sample_weights /= np.sum(sample_weights)
# #
# #     def predict(self, X):
# #         n_samples = X.shape[0]
# #         preds = np.zeros((n_samples, self.classes))
# #
# #         for learner, alpha in self.weak_classifiers:  # 直接解包元组
# #             y_pred = learner.predict(X)  # 获取当前分类器的预测结果
# #
# #             # 为每个样本的预测类别增加alpha权重
# #             for i in range(n_samples):
# #                 preds[i, y_pred[i]] += alpha
# #
# #         return np.argmax(preds, axis=1)  # 返回每个样本得分最高的类别
# #
# #
# # iris = load_iris()
# # X, y = iris.data, iris.target
# # X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.2, random_state=42)
# #
# # base_clf = DecisionTreeClassifier(max_depth=1)
# #
# # my_adaboost_clf = MySAMMEAdaBoost(y, base_clf)
# # my_adaboost_clf.fit(X_train, y_train)
# # y_pred = my_adaboost_clf.predict(X_test)
# # accuracy = accuracy_score(y_test, y_pred)
# # print("自定义 SAMME 准确率:", accuracy)
# #
# #
# #
# # 定义初始值（假设已知或手动输入）
import numpy as np


def jacobi(A, b, x0, tol=1e-4, max_iter=1000):
    """
    雅可比迭代法
    :param A: 系数矩阵
    :param b: 右侧向量
    :param x0: 初始猜测
    :param tol: 容差
    :param max_iter: 最大迭代次数
    :return: 解向量和迭代次数
    """
    n = len(b)
    x = x0.copy()
    x_new = np.zeros_like(x)

    for k in range(max_iter):
        for i in range(n):
            s = np.dot(A[i, :], x) - A[i, i] * x[i]
            x_new[i] = (b[i] - s) / A[i, i]

        if np.linalg.norm(x_new - x, np.inf) < tol:
            return x_new, k + 1

        x = x_new.copy()

    return x, max_iter


def gauss_seidel(A, b, x0, tol=1e-4, max_iter=1000):
    """
    高斯-塞德尔迭代法
    :param A: 系数矩阵
    :param b: 右侧向量
    :param x0: 初始猜测
    :param tol: 容差
    :param max_iter: 最大迭代次数
    :return: 解向量和迭代次数
    """
    n = len(b)
    x = x0.copy()

    for k in range(max_iter):
        x_old = x.copy()

        for i in range(n):
            s1 = np.dot(A[i, :i], x[:i])
            s2 = np.dot(A[i, i + 1:], x_old[i + 1:])
            x[i] = (b[i] - s1 - s2) / A[i, i]

        if np.linalg.norm(x - x_old, np.inf) < tol:
            return x, k + 1

    return x, max_iter


# 定义方程组
A = np.array([[5, 2, 1],
              [-1, 4, 2],
              [2, -3, 10]], dtype=float)
b = np.array([-12, 20, 3], dtype=float)

# 初始猜测
x0 = np.zeros_like(b)

# 使用雅可比迭代法
x_j, iter_j = jacobi(A, b, x0)
print(f"雅可比迭代法结果: {x_j}, 迭代次数: {iter_j}")

# 使用高斯-塞德尔迭代法
x_gs, iter_gs = gauss_seidel(A, b, x0)
print(f"高斯-塞德尔迭代法结果: {x_gs}, 迭代次数: {iter_gs}")

# 与精确解比较
exact_solution = np.linalg.solve(A, b)
print(f"精确解: {exact_solution}")
print(f"雅可比迭代误差: {np.linalg.norm(x_j - exact_solution, np.inf)}")
print(f"高斯-塞德尔迭代误差: {np.linalg.norm(x_gs - exact_solution, np.inf)}")
# import numpy as np
#
# n = 4
# A = np.random.rand(n, n)
# v = np.random.rand(n)
# print(v.shape)
# # 转换为二维行向量
# v_row = v.reshape(1, -1)
#
# # 在矩阵下方拼接
# result = np.vstack((A, v_row))
# print(result.shape)  # (n+1, n)