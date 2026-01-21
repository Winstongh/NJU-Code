from sklearn.preprocessing import LabelEncoder, OneHotEncoder
from sklearn import tree
import matplotlib.pyplot as plt

dataSet = [[0, 0, 0, 0, 'no'],
           [0, 0, 0, 1, 'no'],
           [0, 1, 0, 1, 'yes'],
           [0, 1, 1, 0, 'yes'],
           [0, 0, 0, 0, 'no'],
           [1, 0, 0, 0, 'no'],
           [1, 0, 0, 1, 'no'],
           [1, 1, 1, 1, 'yes'],
           [1, 0, 1, 2, 'yes'],
           [1, 0, 1, 2, 'yes'],
           [2, 0, 1, 2, 'yes'],
           [2, 0, 1, 1, 'yes'],
           [2, 1, 0, 1, 'yes'],
           [2, 1, 0, 2, 'yes'],
           [2, 0, 0, 0, 'no']]

labels = ['Age', 'Job', 'Own House', 'Credit']

def createPlot(myTree,features):
    plt.figure(figsize=(14,8))
    tree.plot_tree(myTree,
              filled=True,
              feature_names=features,
              class_names=["no","yes"],
              rounded=True,
              fontsize=15)

    plt.title("Decision Tree Visualization",
              fontsize=18,
              fontweight='bold',
              pad=20)
    plt.show()

# 提取特征和标签
X = [row[:-1] for row in dataSet]  # 特征（去掉最后一列）
y = [row[-1] for row in dataSet]  # 目标标签（最后一列）

# 用 LabelEncoder 把 'no' 和 'yes' 转换为数值
le = LabelEncoder()
y = le.fit_transform(y)  # 'no' -> 0, 'yes' -> 1

clf = tree.DecisionTreeClassifier(max_depth=4)  # 创建DecisionTreeClassifier()类
clf = clf.fit(X, y)  # 使用数据，构建决策树

print(clf.predict([[1, 1, 1, 0]]))  # 预测
# 结果：1

createPlot(clf,labels)