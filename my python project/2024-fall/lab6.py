import gym
import pygame
import time
import random

import torch
from torch import nn
import torch.nn.functional as F


def policy_loss(n, log_p):
    r = list()
    for i in range(n, 0, -1):
        r.append(i * 1.0)
    r = torch.tensor(r)
    r = (r - r.mean()) / r.std()
    loss = 0
    for pi, ri in zip(log_p, r):
        loss += -pi * ri
    return loss


class CartPolePolicy(nn.Module):
    def __init__(self):
        super(CartPolePolicy, self).__init__()
        # 两个线性层，4*128，128*2
        self.fc1 = nn.Linear(4, 128)
        self.fc2 = nn.Linear(128, 2)
        self.drop = nn.Dropout(p=0.6)

    def forward(self, x):
        x = self.fc1(x)
        x = self.drop(x)
        x = F.relu(x)
        x = self.fc2(x)
        # 决策最终行动向左还是向右
        return F.softmax(x, dim=1)


if __name__ == '__main__':
    pygame.init()
    env = gym.make('CartPole-v1', render_mode='human')
    state, _ = env.reset()

    # 小车位置、速度、杆的角度、尖端速度
    cart_position = state[0]
    cart_speed = state[1]
    pole_angle = state[2]
    pole_speed = state[3]

    time.sleep(3)

    policy = CartPolePolicy()
    policy.eval()

    start_time = time.time()
    max_action = 1000

    step = 0
    fail = False
    for step in range(1, max_action + 1):
        time.sleep(0.3)  # 给人反应的时间

        # 接受用户输入
        keys = pygame.key.get_pressed()
        action = 0
        if not keys[pygame.K_LEFT] and not keys[pygame.K_RIGHT]:
            # 随机设置小车的下一个action
            action = random.choice([0, 1])
        if keys[pygame.K_LEFT]:
            action = 0
        elif keys[pygame.K_RIGHT]:
            action = 1
        # 得到小车的信息
        state, _, done, _, _ = env.step(action)
        # done为真，游戏结束
        if done:
            fail = True
            break
        print(f"step={step},action={action}"
              f"angle={state[2]:.2f} postion={state[0]:.2f} ")
    end_time = time.time()
    game_time = end_time - start_time
