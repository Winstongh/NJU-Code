import pygame
import numpy as np
import random

# 初始化参数
window_size = 800
board_size = 20
cell_size = 40

# 棋盘状态，0为无子，1为白子（玩家），-1为黑子（AI）
board = np.zeros((board_size, board_size))

# Pygame 初始化
pygame.init()
screen = pygame.display.set_mode((window_size, window_size))
pygame.display.set_caption("五子棋")
screen.fill((255, 255, 255))

# 绘制棋盘
for i in range(board_size):
    pygame.draw.line(screen, (0, 0, 0), (cell_size * i, 0), (cell_size * i, window_size), 2)
    pygame.draw.line(screen, (0, 0, 0), (0, cell_size * i), (window_size, cell_size * i), 2)


# 检查是否获胜
def isWin(x, y, color):
    directions = [(1, 0), (0, 1), (1, 1), (1, -1)]
    for dx, dy in directions:
        count = 1
        for step in range(1, 5):
            nx, ny = x + dx * step, y + dy * step
            if 0 <= nx < board_size and 0 <= ny < board_size and board[nx, ny] == color:
                count += 1
            else:
                break
        for step in range(1, 5):
            nx, ny = x - dx * step, y - dy * step
            if 0 <= nx < board_size and 0 <= ny < board_size and board[nx, ny] == color:
                count += 1
            else:
                break
        if count >= 5:
            return True
    return False


# 评估分数
def evaluate_board(board):
    score = 0
    for row in range(board_size):
        for col in range(board_size):
            if board[row][col] == 1:
                score += 1
            elif board[row][col] == -1:
                score -= 1
    return score


# Alpha-Beta 算法
def alpha_beta(board, depth, alpha, beta, is_maximizing):
    if depth == 0 or isWinState(board):
        return evaluate_board(board)

    if is_maximizing:
        max_eval = float('-inf')
        for i in range(board_size):
            for j in range(board_size):
                if board[i, j] == 0:
                    board[i, j] = 1  # 模拟玩家下棋
                    eval = alpha_beta(board, depth - 1, alpha, beta, False)
                    board[i, j] = 0  # 撤销棋子
                    max_eval = max(max_eval, eval)
                    alpha = max(alpha, eval)
                    if beta <= alpha:
                        break
        return max_eval
    else:
        min_eval = float('inf')
        for i in range(board_size):
            for j in range(board_size):
                if board[i, j] == 0:
                    board[i, j] = -1  # 模拟 AI 下棋
                    eval = alpha_beta(board, depth - 1, alpha, beta, True)
                    board[i, j] = 0  # 撤销棋子
                    min_eval = min(min_eval, eval)
                    beta = min(beta, eval)
                    if beta <= alpha:
                        break
        return min_eval

    # 检查当前状态是否获胜（假设有实现）


def isWinState(board):
    for x in range(board_size):
        for y in range(board_size):
            if board[x, y] in [1, -1] and isWin(x, y, board[x, y]):
                return True
    return False


# AI 下棋
def ai_play():
    best_move = None
    best_value = float('-inf')
    depth = 3  # 深度可以根据需要调整

    for i in range(board_size):
        for j in range(board_size):
            if board[i, j] == 0:
                board[i, j] = -1  # 模拟 AI 下棋
                move_value = alpha_beta(board, depth, float('-inf'), float('inf'), True)
                board[i, j] = 0  # 撤销棋子

                if move_value > best_value:
                    best_value = move_value
                    best_move = (i, j)

    return best_move if best_move else (random.randint(0, 19), random.randint(0, 19))


# 下白棋
def use_white(x, y):
    if board[x, y] != 0:
        return
    pygame.draw.circle(screen, (255, 255, 255), (x * cell_size + cell_size // 2, y * cell_size + cell_size // 2), 15)
    board[x, y] = 1
    pygame.display.flip()


# 下黑棋
def use_black(x, y):
    if board[x, y] != 0:
        return
    pygame.draw.circle(screen, (0, 0, 0), (x * cell_size + cell_size // 2, y * cell_size + cell_size // 2), 15)
    board[x, y] = -1
    pygame.display.flip()


# 游戏主循环
def play():
    running = True
    while running:
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False
            elif event.type == pygame.MOUSEBUTTONDOWN:
                if event.button == 1:
                    mouse_x, mouse_y = pygame.mouse.get_pos()
                    mouse_x = mouse_x // cell_size
                    mouse_y = mouse_y // cell_size
                    if 0 <= mouse_x < board_size and 0 <= mouse_y < board_size:
                        use_white(mouse_x, mouse_y)
                        if isWin(mouse_x, mouse_y, 1):
                            print("玩家获胜！")
                            running = False

                            # AI 下棋
                        ai_x, ai_y = ai_play()
                        use_black(ai_x, ai_y)
                        if isWin(ai_x, ai_y, -1):
                            print("AI获胜！")
                            running = False


if __name__ == "__main__":
    play()
    pygame.quit()