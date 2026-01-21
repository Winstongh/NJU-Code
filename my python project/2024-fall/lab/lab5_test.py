import torch
import torchvision
import torchvision.transforms as transforms
import torch.nn as nn
import torch.nn.functional as F
import torch.optim as optim

# 1. 加载并规范化 CIFAR10
transform = transforms.Compose([
    transforms.ToTensor(),
    transforms.Normalize((0.5, 0.5, 0.5), (0.5, 0.5, 0.5))
])

batch_size = 4

# 加载训练数据集
trainset = torchvision.datasets.CIFAR10(root='./data', train=True,
                                        download=True, transform=transform)
# 创建训练集的 DataLoader
trainloader = torch.utils.data.DataLoader(trainset, batch_size=batch_size,
                                          shuffle=True, num_workers=2)
# 加载测试集
testset = torchvision.datasets.CIFAR10(root='./data', train=False,
                                       download=True, transform=transform)
# 创建测试集的 DataLoader
testloader = torch.utils.data.DataLoader(testset, batch_size=batch_size,
                                         shuffle=False, num_workers=2)

class Net(nn.Module):
    def __init__(self):
        super().__init__()
        self.conv1 = nn.Conv2d(3, 6, 5)
        self.pool = nn.MaxPool2d(2, 2)
        self.conv2 = nn.Conv2d(6, 16, 5)
        self.fc1 = nn.Linear(16 * 5 * 5, 120)
        self.fc2 = nn.Linear(120, 84)
        self.fc3 = nn.Linear(84, 10)

    def forward(self, x):
        x = self.pool(F.relu(self.conv1(x)))
        x = self.pool(F.relu(self.conv2(x)))
        x = torch.flatten(x, 1)  # flatten all dimensions except batch
        x = F.relu(self.fc1(x))
        x = F.relu(self.fc2(x))
        x = self.fc3(x)
        return x

def test_model(net, testloader):
    correct = 0
    total = 0
    with torch.no_grad():  # No need to track gradients during inference
        for data in testloader:
            images, labels = data
            # Send data to GPU if available
            if torch.cuda.is_available():
                images, labels = images.cuda(), labels.cuda()
                net.cuda()
            outputs = net(images)
            _, predicted = torch.max(outputs, 1)
            total += labels.size(0)
            correct += (predicted == labels).sum().item()

    accuracy = 100 * correct / total
    print(f'Accuracy of the network on the 10000 test images: {accuracy:.2f} %')

if __name__ == '__main__':
    PATH = './cifar_net.pth'
    net = Net()

    # Check if CUDA is available and load the model to GPU if possible
    if torch.cuda.is_available():
        print("CUDA is available. Using GPU for inference.")
        net.cuda()  # Move model to GPU
    else:
        print("CUDA is not available. Using CPU for inference.")

    try:
        net.load_state_dict(torch.load(PATH, weights_only=True))
        print("Model weights loaded successfully.")
    except Exception as e:
        print(f"Error loading model: {e}")
        # Optionally, retrain the model or handle the error as needed
        # For this example, we just proceed without the model weights.

    test_model(net, testloader)
