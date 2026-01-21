# import random
# counts=3
# answer=random.randint(10,100)
# while counts>0:
#     temp=input("猜数字：")
#     guess=int(temp)
#     if guess==answer:
#         print("答对了")
#         print("但是什么都没有")
#         break
#     else:
#         if guess<answer:
#             print("小")
#         else:
#             print("大")
#         counts-=1
#
#
#
#
# print("游戏结束")
# x = "Python"
# y = "is"
# z = "awesome"
# print(x, y, z)

# x = "Python"
# y = "is"
# z = "awesome"
# print(x+y+z)

# x = 5
# y = 10
# print(x + y)

# b = "Hello, World!"
# print(b[:5])
# b = "Hello, World!"
# print(b[-5:-2])

# a = "Hello, World!"
# print(a.replace("H", "J"))
#
# a = "Hello, World!"
# print(2^5) # returns ['Hello', ' World!']

# fruits = ("apple", "banana", "cherry", "strawberry", "raspberry")
#
# (green, yellow, *red) = fruits
#
# print(green)
# print(yellow)
# print(red)
# fruits = ("apple", "mango", "papaya", "pineapple", "cherry")
#
# (green, *tropic, red) = fruits
#
# print(green)
# print(tropic)
# print(red)

# fruits = ("apple", "banana", "cherry")
# mytuple = fruits * 2
#
# print(mytuple)

# set1 = {"apple", "banana", "cherry"}
# set2 = {"google", "microsoft", "apple"}
#
# set3 = set1 ^ set2
# print(set3)

# thisdict = {
#   "brand": "Ford",
#   "model": "Mustang",
#   "year": 1964
# }
# thisdict.popitem()
# print(thisdict)
import numpy as np
import tkinter as tk
from tkinter import messagebox
import random

# 棋盘大小
BOARD_SIZE = 15

# 棋盘类
class Gobang:
    def __init__(self):
        self.board = np.zeros((BOARD_SIZE, BOARD_SIZE), dtype=int)
        self.current_player = 1  # 1 为白棋，-1 为黑棋

    def place_piece(self, x, y):
        if self.board[x][y] == 0:
            self.board[x][y] = self.current_player
            return True
        return False

    def check_winner(self, x, y):
        def check_direction(dx, dy):
            count = 0
            for direction in [1, -1]:  # 正向和反向
                nx, ny = x, y
                while 0 <= nx < BOARD_SIZE and 0 <= ny < BOARD_SIZE and self.board[nx][ny] == self.current_player:
                    count += 1
                    nx += dx * direction
                    ny += dy * direction
            return count - 1  # 减去自己中的一个

        directions = [(1, 0), (0, 1), (1, 1), (1, -1)]
        for dx, dy in directions:
            if check_direction(dx, dy) >= 4:  # 4 是因为当前落子要算上
                return True
        return False

    def switch_player(self):
        self.current_player *= -1

    def ai_move(self):
        # 简单的AI逻辑，随机选择位置
        available_moves = [(x, y) for x in range(BOARD_SIZE) for y in range(BOARD_SIZE) if self.board[x][y] == 0]
        if available_moves:
            x, y = random.choice(available_moves)
            self.board[x][y] = -1  # AI 为黑棋


class GobangGUI:
    def __init__(self, master):
        self.master = master
        self.master.title("五子棋")
        self.game = Gobang()
        self.buttons = [[None for _ in range(BOARD_SIZE)] for _ in range(BOARD_SIZE)]
        self.create_board()

    def create_board(self):
        for x in range(BOARD_SIZE):
            for y in range(BOARD_SIZE):
                button = tk.Button(self.master, text='', width=4, height=2,
                                   command=lambda x=x, y=y: self.player_move(x, y))
                button.grid(row=x, column=y)
                self.buttons[x][y] = button

    def player_move(self, x, y):
        if self.game.place_piece(x, y):
            self.update_button(x, y, '●')
            if self.game.check_winner(x, y):
                messagebox.showinfo("游戏结束", "你赢了！")
                self.reset_game()
            else:
                self.game.ai_move()
                self.ai_turn()

    def ai_turn(self):
        for x in range(BOARD_SIZE):
            for y in range(BOARD_SIZE):
                if self.game.board[x][y] == -1:
                    self.update_button(x, y, '○')
                    if self.game.check_winner(x, y):
                        messagebox.showinfo("游戏结束", "AI 赢了！")
                        self.reset_game()
                        return

    def update_button(self, x, y, text):
        self.buttons[x][y].config(text=text)

    def reset_game(self):
        self.game = Gobang()
        for x in range(BOARD_SIZE):
            for y in range(BOARD_SIZE):
                self.buttons[x][y].config(text='')


if __name__ == "__main__":
    root = tk.Tk()
    game_gui = GobangGUI(root)
    root.mainloop()