from sklearn.datasets import load_diabetes
from sklearn.model_selection import train_test_split
from sklearn.tree import DecisionTreeRegressor, plot_tree
from sklearn.metrics import mean_squared_error, r2_score
import matplotlib.pyplot as plt

data = load_diabetes()

X = data.data  # 特征
y = data.target  # 目标值

X_train, X_test, y_train, y_test = (
    train_test_split(X, y, test_size=0.2, random_state=42))

regressor = DecisionTreeRegressor(max_depth=3, random_state=42)
regressor = regressor.fit(X_train, y_train)

plt.figure(figsize=(12, 8))
plot_tree(regressor,
          filled=True,
          feature_names=data.feature_names,
          rounded=True,
          fontsize=6)
plt.title("Decision Tree Visualization")
plt.show()

y_pred = regressor.predict(X_test)

# 计算均方误差
mse = mean_squared_error(y_test, y_pred)
print(mse)

# 计算决定系数
r2 = r2_score(y_test, y_pred)
print(r2)