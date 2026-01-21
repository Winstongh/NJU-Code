import numpy as np


# 初始化棋盘
def initialize_board():
    return np.zeros((3, 3), dtype=int)  # 0 = 空格, 1 = 玩家, -1 = AI  


# 打印棋盘
def print_board(board):
    symbols = {1: 'X', -1: 'O', 0: '.'}
    for row in board:
        print(" | ".join(symbols[x] for x in row))
        print("-" * 9)

    # 检查胜利


def check_win(board):
    for row in board:
        if np.all(row == 1): return 1  # 玩家胜利  
        if np.all(row == -1): return -1  # AI胜利  
    for col in range(3):
        if np.all(board[:, col] == 1): return 1
        if np.all(board[:, col] == -1): return -1
    if np.all(np.diag(board) == 1) or np.all(np.diag(np.fliplr(board)) == 1): return 1
    if np.all(np.diag(board) == -1) or np.all(np.diag(np.fliplr(board)) == -1): return -1
    if np.all(board != 0): return 0  # 平局  
    return None  # 游戏继续  


# α-β剪枝算法实现
def alpha_beta(board, depth, alpha, beta, maximizing_player):
    winner = check_win(board)
    if winner is not None:
        return winner  # 返回胜负结果  

    if maximizing_player:
        max_eval = float('-inf')
        for i in range(3):
            for j in range(3):
                if board[i][j] == 0:  # 找到空位  
                    board[i][j] = -1  # AI走  
                    eval = alpha_beta(board, depth + 1, alpha, beta, False)
                    board[i][j] = 0  # 撤销决策  
                    max_eval = max(max_eval, eval)
                    alpha = max(alpha, eval)
                    if beta <= alpha:
                        break  # β剪枝  
        return max_eval
    else:
        min_eval = float('inf')
        for i in range(3):
            for j in range(3):
                if board[i][j] == 0:  # 找到空位  
                    board[i][j] = 1  # 玩家走  
                    eval = alpha_beta(board, depth + 1, alpha, beta, True)
                    board[i][j] = 0  # 撤销决策  
                    min_eval = min(min_eval, eval)
                    beta = min(beta, eval)
                    if beta <= alpha:
                        break  # α剪枝  
        return min_eval

    # 找到最佳移动


def find_best_move(board):
    best_value = float('-inf')
    best_move = None
    for i in range(3):
        for j in range(3):
            if board[i][j] == 0:  # 找到空位  
                board[i][j] = -1  # AI走  
                move_value = alpha_beta(board, 2, float('-inf'), float('inf'), False)
                board[i][j] = 0  # 撤销决策  
                if move_value > best_value:
                    best_value = move_value
                    best_move = (i, j)
    return best_move


# 主游戏循环
def main():
    board = initialize_board()
    print_board(board)

    while True:
        # 玩家移动  
        row, col = map(int, input("输入你的移动 (行 列): ").split())
        if board[row][col] != 0:
            print("该位置已被占用，请重新移动！")
            continue
        board[row][col] = 1  # 玩家走  
        print_board(board)
        if check_win(board) is not None:
            print("游戏结束！")
            break

            # AI移动
        best_move = find_best_move(board)
        if best_move:
            board[best_move] = -1  # AI走  
            print("AI的移动：", best_move)
            print_board(board)
            if check_win(board) is not None:
                print("游戏结束！")
                break


if __name__ == "__main__":
    main()