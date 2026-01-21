"""棋盘的一到十五是有意义的"""

import pygame
import random
import numpy as np

window_size = 802
board = np.zeros((20, 20))  # 棋盘状态,无子为0，ai黑子为-1，白子为1



# 初始化棋盘
def init():
    pygame.init()
    global screen
    screen = pygame.display.set_mode((window_size, window_size))
    pygame.display.set_caption("五子棋")

    # 绘制棋盘
    screen.fill("#808080")
    background = pygame.Surface((702, 702))
    background.fill((0, 0, 0))
    screen.blit(background, (50, 50))
    grid = pygame.Surface((48, 48))  # 间隔为2
    grid.fill(color="#DD954F")
    for j in range(14):
        for i in range(14):
            screen.blit(grid, (52 + i * 50, 52 + j * 50))


def evaluate(m, n, color):
    """
    评估函数，根据五子棋棋型给出得分，包括对敌方棋子的威胁评估。
    :param m: 当前放置棋子的行坐标
    :param n: 当前放置棋子的列坐标
    :param color: 当前棋子的颜色（1 表示白子，-1 表示黑子）
    :return: 当前棋子位置的评分
    """
    directions = [(0, 1), (1, 0), (1, 1), (1, -1)]  # 水平、垂直、对角线两方向
    score = 0

    for dx, dy in directions:
        line = [0] * 9
        for i in range(-4, 5):
            x, y = m + i * dx, n + i * dy
            if 1 <= x <= 15 and 1 <= y <= 15:
                line[i + 4] = board[x][y]
            else:
                line[i + 4] = None  # 超出边界设为None
        score += score_line(line, color)
        score += score_line(line, -color)  *1.1 # 对手的威胁分数给予0.8倍的权重

    return score


def score_line(line, color):
    opponent = -color
    score = 0

    patterns = {
        (color, 0, 0, 0, 0): 1,
        (0, color, 0, 0, 0): 1,
        (0, 0, color, 0, 0): 1,
        (0, 0, 0, color, 0): 1,
        (0, 0, 0, 0, color): 1,
        (0, color, color, 0, 0): 10,
        (0, 0, color, color, 0): 10,
        (0, color, color, color, 0): 100,
        (color, color, color, 0, 0): 100,
        (0, 0, color, color, color): 100,
        (0, color, color, 0, color): 100,
        (color, 0, color, color, 0): 100,
        (color, color, color, 0, color): 5000,
        (color, color, color, color,0): 5000,
        (0, color, color, color, color): 5000,
        (color, color, color, color, color): 100000
    }

    opponent_patterns = {
        (opponent, 0, 0, 0, 0): 1,
        (0, opponent, 0, 0, 0): 1,
        (0, 0, opponent, 0, 0): 1,
        (0, 0, 0, opponent, 0): 1,
        (0, 0, 0, 0, opponent): 1,

        (opponent, opponent, 0,0, 0): 11,
        (0, opponent, opponent, 0, 0): 11,
        (0, 0, opponent, opponent, 0): 11,
        (0, 0,0, opponent, opponent): 11,

        (color, opponent, opponent, opponent, 0): 101,
        (0, opponent, opponent, opponent, color): 101,

        (0, opponent, opponent, opponent, 0): 101,
        (opponent, opponent, opponent, 0, 0): 101,
        (0, 0, opponent, opponent, opponent): 101,
        (0, opponent, opponent, 0, opponent): 101,
        (opponent, 0, opponent, opponent, 0): 101,

        (opponent, opponent, opponent, 0, opponent): 501,
        (opponent, 0, opponent, opponent, opponent): 501,
        (opponent, opponent, 0,opponent,  opponent): 501,
        (opponent, opponent, opponent, opponent, color): 501,
        (opponent, opponent, opponent, opponent, 0): 5001,
        (0, opponent, opponent, opponent, opponent): 5001,
        (opponent, opponent, opponent, opponent, opponent): 100001
    }

    for i in range(5):
        segment = tuple(line[i:i + 5])
        if segment in patterns:
            score += patterns[segment]
        if segment in opponent_patterns:
            score += opponent_patterns[segment]

    return score



def alpha_beta(x, y, depth, is_maximizing_player, alpha, beta):
    color = -1 if is_maximizing_player else 1
    if depth == 0:
        return evaluate(x, y, color)
    # 访问每一个可能的节点
    if is_maximizing_player:
        max_eval = float('-inf')
        for i in range(1, 16):
            for j in range(1, 16):
                if board[i][j] != 0 :
                    continue
                board[i][j] = color
                eval = alpha_beta(i, j, depth - 1, False, alpha, beta)
                board[i][j] = 0
                max_eval = max(max_eval, eval)
                alpha = max(alpha, eval)
                if beta <= alpha:
                    break
        return max_eval
    else:
        min_eval = float('inf')
        for i in range(1, 16):
            for j in range(1, 16):
                if board[i][j] != 0:
                    continue
                board[i][j] = color
                eval = alpha_beta(x, y, depth - 1, True, alpha, beta)
                board[i][j] = 0
                min_eval = min(min_eval, eval)
                beta = min(beta, eval)
                if beta <= alpha:
                    break  # α剪枝
        return min_eval


def countDirect(x, y, dx, dy, count, color):
    if (board[x][y] == color):
        count += 1
        x += dx
        y += dy
        return countDirect(x, y, dx, dy, count, color)
    else:
        return count


# 检查是否获胜
def isWin(x, y, color):
    direct = [(1, 1), (0, -1), (1, 0), (-1, 1)]
    for dx, dy in direct:
        count = 0
        count = countDirect(x, y, -dx, -dy, count, color) + countDirect(x + dx, y + dy, dx, dy, count, color)
        if (count >= 5):
            return True
    return False


# 获取行列
def get_xy(n):
    return round(n / 50)

# 下白棋
def use_white(x, y):
    if (board[x, y] != 0):
        return
    a = 170
    b = 170
    c = 170
    d = 0.02
    for i in range(50):
        pygame.draw.circle(screen, (a, b, c), (x * 50, y * 50), 20, 0)
        a += 1
        b += 1
        c += 1
        d += 0.08
    board[x, y] = 1
    pygame.display.flip()
# 下黑棋
def use_black(x, y):
    if (board[x, y] != 0):
        return
    a = 20
    b = 20
    c = 20
    d = 0.01
    for i in range(50):
        pygame.draw.circle(screen, (a, b, c), (x * 50, y * 50), 20, 0)
        a += 1
        b += 1
        c += 1
        d += 0.08
    board[x, y] = -1
    pygame.display.flip()

count = 1

def ai_play():
    global count
    m = 1
    n = 1
    score = 0
    # 第一步棋
    if count == 1:
        count += 1
        for i in range(1, 16):
            for j in range(1, 16):
                if board[i][j] == 1:
                    m = i + 1
                    n = j
                    return m, n,score
    s_x=1
    #找到行
    for i in range(1, 16):
        for j in range(1, 16):
            if board[i][j]!=0:
                s_x=i
                break

    s_x=max(1,s_x-5)

    for i in range(s_x, 16):
        for j in range(1, 16):
            if board[i][j] == 0:
                board[i][j]=-1
                temp = alpha_beta(i, j, 2, False, -float('inf'), float('inf'))
                board[i][j] = 0
                print(i,",",j,"",temp)
                if score < temp:
                    score = temp
                    m = i
                    n = j
    return m, n,score


def play():
    running = True
    while running:
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False
            elif event.type == pygame.MOUSEBUTTONDOWN:
                if event.button == 1:
                    # 我在下棋
                    mouse_x, mouse_y = pygame.mouse.get_pos()
                    mouse_x = get_xy(mouse_x)
                    mouse_y = get_xy(mouse_y)
                    if (mouse_x >= 16):
                        mouse_x = 15
                    if (mouse_x <= 1):
                        mouse_x = 1
                    if (mouse_y >= 16):
                        mouse_y = 15
                    if (mouse_y <= 1):
                        mouse_y = 1
                    if board[mouse_x, mouse_y] == 0:
                        use_white(mouse_x, mouse_y)
                        if isWin(mouse_x, mouse_y, board[mouse_x, mouse_y]):
                            running = False
                            return
                        # AI下棋
                        ai_x, ai_y,score = ai_play()
                        use_black(ai_x, ai_y)
                        print(f"AI plays at: ({ai_x}, {ai_y}) with score: {score}")
                        if isWin(ai_x, ai_y, board[ai_x, ai_y]):
                            running = False


if __name__ == "__main__":
    init()
    pygame.display.flip()
    play()