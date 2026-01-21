# class Person:
#     def __init__(self, name,age):
#         self.name=name
#         self.age=age
#     def set_name(self,name):
#         self.name=name
#     def set_age(self,age):
#         self.age=age
#     def get_name(self):
#         return self.name
#     def get_age(self):
#         return self.age
#
# class Rectangle:
#     def __init__(self, length,width):
#         self.length=length
#         self.width=width
for x in range(1,10):
    for y in range(1,x+1):
        print(x,"*",y,"=",x*y,end=" ")
    print("\n")


