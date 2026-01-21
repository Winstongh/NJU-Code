import gym
import pygame
import torch
from torch import nn
import torch.nn.functional as F
import time
from torch.distributions import Categorical

def policy_loss(n, log_p):
    r = list()
    for i in range(n, 0, -1):
        r.append(i * 1.0)
    r = torch.tensor(r).float()
    r = (r - r.mean()) / r.std()
    loss = 0
    for pi, ri in zip(log_p, r):
        loss += -pi * ri
    return loss

class CartPolePolicy(nn.Module):
    def __init__(self):
        super(CartPolePolicy, self).__init__()
        self.fc1 = nn.Linear(4, 128)
        self.fc2 = nn.Linear(128, 2)
        self.drop = nn.Dropout(p=0.6)

    def forward(self, x):
        x = self.fc1(x)
        x = self.drop(x)
        x = F.relu(x)
        x = self.fc2(x)
        return F.softmax(x, dim=1)

def train_model(env, policy, optimizer, max_episode=1000, max_action=10000, max_steps=5000):
    for episode in range(1, max_episode + 1):
        state, _ = env.reset()
        step = 0
        log_p = list()

        for step in range(1, max_action + 1):
            state = torch.from_numpy(state).float().unsqueeze(0)
            probs = policy(state)

            m = Categorical(probs)
            action = m.sample()

            state, _, done, _, _ = env.step(action.item())

            if done:
                break

            log_p.append(m.log_prob(action))

        if step > max_steps:
            print("over")
            print(episode, " ", step)
            break

        optimizer.zero_grad()
        loss = policy_loss(step, log_p)
        loss.backward()
        optimizer.step()

        if episode % 10 == 0:
            print(episode, " ", step)

    torch.save(policy.state_dict(), 'cartpole.pth')

def test_model(env, policy, max_action=1000):
    state, _ = env.reset()#启动环境
    policy.load_state_dict(torch.load("cartpole.pth"))
    policy.eval()

    start_time = time.time()
    fail = False
    for step in range(1, max_action + 1):
        time.sleep(0.3)
        state = torch.from_numpy(state).float().unsqueeze(0)
        probs = policy(state)
        action = torch.argmax(probs, dim=1).item()
        # 得到小车的信息
        state, _, done, _, _ = env.step(action)
        # done为真，游戏结束
        if done:
            fail = True
            break
        print(f"step={step}, action={action} angle={state[2]:.2f} position={state[0]:.2f}")

    end_time = time.time()
    game_time = end_time - start_time
    print(f"Game finished in {game_time:.2f} seconds")


if __name__ == '__main__':
    pygame.init()
    env = gym.make('CartPole-v1', render_mode='human')
    env.reset(seed=543)
    torch.manual_seed(543)

    policy = CartPolePolicy()
    optimizer = torch.optim.Adam(policy.parameters(), lr=0.01)

    train_model(env, policy, optimizer)

    test_model(env, policy)


