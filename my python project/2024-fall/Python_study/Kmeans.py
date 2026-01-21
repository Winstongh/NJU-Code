import numpy as np

# 数据集 X
X = np.array([
    [5.9, 3.2],
    [4.6, 2.9],
    [6.2, 2.8],
    [4.7, 3.2],
    [5.5, 4.2],
    [5.0, 3.0],
    [4.9, 3.1],
    [6.7, 3.1],
    [6.5, 3.0],
    [5.1, 3.8],
    [6.0, 3.0]
])

# 初始聚类中心
centroids = np.array([
    [6.2, 3.2],
    [6.6, 3.7],
    [6.5, 3.0]
])


# 欧式距离函数
def euclidean_distance(a, b):
    return (np.sum((a - b) ** 2))


# K-Means 聚类算法
def kmeans(X, centroids, max_iterations=100):
    for _ in range(max_iterations):
        # 1. 为每个数据点分配聚类
        labels = []
        for x in X:
            distances = [euclidean_distance(x, centroid) for centroid in centroids]
            label = np.argmin(distances)  # 获取距离最近的聚类中心的索引
            labels.append(label)

        labels = np.array(labels)

        # 2. 更新聚类中心
        new_centroids = np.array([X[labels == i].mean(axis=0) for i in range(len(centroids))])

        # 3. 检查收敛 (如果聚类中心没有变化)
        if np.all(new_centroids == centroids):
            break

        centroids = new_centroids  # 更新聚类中心

    return centroids, labels


# 运行 K-Means 聚类
final_centroids, final_labels = kmeans(X, centroids)

print("最终聚类中心：")
print(final_centroids)
print("数据点的聚类标签：")
print(final_labels)