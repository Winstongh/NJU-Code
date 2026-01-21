# import math
# def quadratic(a,b,c):
#     return (-b+(b*b-4*a*c)**0.5)/2,(-b-(b**2-4*a*c)**0.5)/2
# x = lambda a : a + 10
# print(x(5))
# import numpy as np
# identity = np.eye(3)  # 创建 3x3 的单位矩阵
# print(identity)

# class Person:
#   def __init__(self, name, age):
#     self.name = name
#     self.age = age
#
#   def __str__(self):
#     return f"{self.name}({self.age})"
#
# p1 = Person("John", 36)
#
# print(p1)
class Person:
  def __init__(self, fname, lname):
    self.firstname = fname
    self.lastname = lname

  def printname(self):
    print(self.firstname, self.lastname)

#Use the Person class to create an object, and then execute the printname method:

x = Person("John", "Doe")
x.printname()