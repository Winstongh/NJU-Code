import numpy as np
import matplotlib.pyplot as plt
import pandas as pd

filePath="D:\\Python_study\\titanic.csv"

#读入数据文件，一共891个人
data=pd.read_csv(filePath)

#过滤信息
data.drop("PassengerId",axis=1,inplace=True)
data.drop("Name",axis=1,inplace=True)
data.drop("SibSp",axis=1,inplace=True)
data.drop("Parch",axis=1,inplace=True)
data.drop("Ticket",axis=1,inplace=True)
data.drop("Cabin",axis=1,inplace=True)#缺失太多数据

#补全信息
data["Age"]=data["Age"].fillna(data["Age"].mean())
# print(data["Embarked"].value_counts())
data["Embarked"]=data["Embarked"].fillna("S")

#性别
gender_counts=data["Sex"].value_counts()
male_counts=gender_counts["male"]
female_counts=gender_counts["female"]

gender_lables=["Male","Female"]
plt.pie([male_counts,female_counts],labels=gender_lables,autopct="%1.1f%%")
plt.title("Gender Distribution",fontsize=20)
plt.show()

#年龄
counts, bins, patches=plt.hist(data["Age"],histtype="bar", edgecolor='black',bins=10,rwidth=1,range=(0,100),label="年龄分布")
plt.title("Age Distribution",fontsize=20)  # 图表标题
plt.xlabel('Value', fontsize=14)
plt.ylabel('Frequency', fontsize=14)
for count,x in zip(counts,bins):
    plt.text(x+(bins[1]-bins[0])/2,count,int(count),ha="center",va="bottom")
plt.show()

# 分析性别对⽣还概率的影响
gender_survival=data.groupby('Sex')['Survived'].mean()
# print(gender_survival)
bars=plt.bar(["female","male"],[gender_survival["female"],gender_survival["male"]])
plt.title('The impact of gender on survival rate',fontsize=20)
plt.xlabel('Gender')
plt.ylabel('Survival  rate')
plt.ylim(0, 1)
for bar in bars:
    height=bar.get_height()
    plt.text(bar.get_x()+bar.get_width()/2,height,round(height,2),ha="center",va="bottom")
plt.show()

#分析船舱等级对⽣还概率的影响
pclass_survival=data.groupby('Pclass')['Survived'].mean()
# print(pclass_survival)
bars=plt.bar(["1","2","3"],[pclass_survival[1],pclass_survival[2],pclass_survival[3]])
plt.title('The impact of Pclass on survival rate',fontsize=20)
plt.xlabel('Pclass')
plt.ylabel('Survival  rate')
plt.ylim(0, 1)
for bar in bars:
    plt.text(bar.get_x()+bar.get_width()/2,bar.get_height(),round(bar.get_height(),2),ha="center",va="bottom")
plt.show()


#分析年龄对⽣还概率的影响
data["AgeGroup"]=pd.cut(data["Age"],bins=[0,10,20,30,40,50,60,70,80],labels=[1,2,3,4,5,6,7,8])
age_survival=data.groupby('AgeGroup',observed=False)['Survived'].mean()
# print(age_survival)
bars=plt.bar(["[0,10]","[10,20]","[20,30]","[30,40]","[40,50]","[50,60]","[60,70]","[70,80]"],
        [age_survival[1],age_survival[2],age_survival[3],age_survival[4],
         age_survival[5],age_survival[6],age_survival[7],age_survival[8]])
plt.title("The impact of Age on survival rate",fontsize=20)
plt.xlabel('Age')
plt.ylabel('Survival  rate')
plt.ylim(0, 1)
for bar in bars:
    plt.text(bar.get_x()+bar.get_width()/2,bar.get_height(),round(bar.get_height(),2),ha="center",va="bottom")
plt.show()