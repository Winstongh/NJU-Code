from sklearn.datasets import load_iris
from sklearn.tree import DecisionTreeClassifier, plot_tree
import matplotlib.pyplot as plt

data = load_iris()

X = data.data
y = data.target

# 创建并训练决策树模型
clf = DecisionTreeClassifier()
clf = clf.fit(X, y)

# 绘制决策树
plt.figure(figsize=(12, 8))
plot_tree(clf,
          filled=True,
          feature_names=data.feature_names,
          class_names=data.target_names,
          rounded=True,
          fontsize=8)
plt.title("Decision Tree Visualization")
plt.show()

