import torch
import torchvision
import torchvision.transforms as transforms
import torch.nn as nn
import torch.optim as optim
import torch.nn.functional as F

# 数据增强和预处理
transform = transforms.Compose([
    transforms.RandomHorizontalFlip(),
    transforms.RandomCrop(32, padding=4),
    transforms.ToTensor(),
    transforms.Normalize((0.5, 0.5, 0.5), (0.5, 0.5, 0.5))
])

batch_size = 4

# 加载训练和测试数据集
trainset = torchvision.datasets.CIFAR10(root='./data', train=True, download=True, transform=transform)
trainloader = torch.utils.data.DataLoader(trainset, batch_size=batch_size, shuffle=True, num_workers=2)
testset = torchvision.datasets.CIFAR10(root='./data', train=False, download=True, transform=transform)
testloader = torch.utils.data.DataLoader(testset, batch_size=batch_size, shuffle=False, num_workers=2)

# 定义模型
class Net(nn.Module):
    def __init__(self):
        super(Net, self).__init__()
        # 第一个卷积层：输入 3 通道，输出 32 通道，卷积核大小 3，padding 1
        self.conv1 = nn.Conv2d(3, 32, 3, padding=1)
        self.bn1 = nn.BatchNorm2d(32)  # Batch Normalization
        # 第二个卷积层：输入 32 通道，输出 64 通道，卷积核大小 3，padding 1
        self.conv2 = nn.Conv2d(32, 64, 3, padding=1)
        self.bn2 = nn.BatchNorm2d(64)  # Batch Normalization
        # 第三个卷积层：输入 64 通道，输出 128 通道，卷积核大小 3，padding 1
        self.conv3 = nn.Conv2d(64, 128, 3, padding=1)
        self.bn3 = nn.BatchNorm2d(128)  # Batch Normalization
        self.pool = nn.MaxPool2d(2, 2)

        # 适应卷积后的输出形状，增加全连接层
        self.fc1 = nn.Linear(128 * 4 * 4, 120)
        self.fc2 = nn.Linear(120, 84)
        self.fc3 = nn.Linear(84, 10)

    def forward(self, x):
        # 卷积层 + ReLU 激活函数 + Batch Normalization + 池化层
        x = self.pool(F.relu(self.bn1(self.conv1(x))))
        x = self.pool(F.relu(self.bn2(self.conv2(x))))
        x = self.pool(F.relu(self.bn3(self.conv3(x))))
        x = torch.flatten(x, 1)  # 展平为一维
        x = F.relu(self.fc1(x))  # 全连接层 1
        x = F.relu(self.fc2(x))  # 全连接层 2
        x = self.fc3(x)  # 输出层
        return x





# 程序入口
if __name__ == '__main__':
    # 初始化网络和优化器
    net = Net()
    optimizer = optim.Adam(net.parameters(), lr=0.001)
    scheduler = torch.optim.lr_scheduler.StepLR(optimizer, step_size=5, gamma=0.1)

    # 定义损失函数
    criterion = nn.CrossEntropyLoss()

    # 训练模型
    for epoch in range(2):  # 训练 10 个周期
        running_loss = 0.0
        correct = 0
        total = 0

        for i, data in enumerate(trainloader, 0):
            inputs, labels = data

            # 清空梯度
            optimizer.zero_grad()

            # 前向传播 + 反向传播 + 优化
            outputs = net(inputs)
            loss = criterion(outputs, labels)
            loss.backward()
            optimizer.step()

            # 计算损失
            running_loss += loss.item()

            # 计算准确率
            _, predicted = torch.max(outputs, 1)
            total += labels.size(0)
            correct += (predicted == labels).sum().item()

            if i % 2000 == 1999:  # 每 2000 个小批量打印一次
                print(f'[{epoch + 1}, {i + 1}] loss: {running_loss / 2000:.3f}')
                running_loss = 0.0

        # 每个 epoch 后调整学习率
        scheduler.step()

        # 打印训练准确率
        print(f'Accuracy of the network on the train images: {100 * correct / total:.2f}%')

        # 在测试集上评估准确率
        correct = 0
        total = 0
        with torch.no_grad():  # 在测试时不需要计算梯度
            for data in testloader:
                images, labels = data
                outputs = net(images)
                _, predicted = torch.max(outputs, 1)
                total += labels.size(0)
                correct += (predicted == labels).sum().item()

        print(f'Accuracy of the network on the 10000 test images: {100 * correct / total:.2f}%')

    print('Finished Training')

    # 保存模型
    PATH = './cifar_net.pth'
    torch.save(net.state_dict(), PATH)
