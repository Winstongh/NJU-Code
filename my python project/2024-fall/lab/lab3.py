#导入相关包
import warnings
warnings.filterwarnings('ignore')
import numpy as np
import pandas as pd

#导入数据
filePath1="D:\\lab\\train.csv"
filePath2="D:\\lab\\test.csv"

train=pd.read_csv(filePath1)
test=pd.read_csv(filePath2)

# 合并数据集
full = train._append(test, ignore_index=True)
# print(full.describe())
# full.info()
#缺失值有：Age,Fare,Cabin（缺很多）,Embarked

#填充缺失值
full['Age']=full['Age'].fillna( full['Age'].mean())
full['Fare'] = full['Fare'].fillna( full['Fare'].mean())

# print(full['Embarked'].value_counts())
#最多的是S
full['Embarked'] = full['Embarked'].fillna('S')
#船舱为U(Unknown)
full['Cabin'] = full['Cabin'].fillna( 'U' )

# full.info()
# full.head()
#填充完成

#处理数据
sex_mapDict={'male':1,
            'female':0}
#map函数：对Series每个数据应用自定义的函数计算
full['Sex']=full['Sex'].map(sex_mapDict)

embarkedDf = pd.get_dummies(full['Embarked'], prefix='Embarked')
full = pd.concat([full, embarkedDf], axis=1)
full.drop('Embarked', axis=1, inplace=True)

pclassDf = pd.get_dummies( full['Pclass'] , prefix='Pclass' )
full=pd.concat([full,pclassDf],axis=1)
full.drop('Pclass', axis=1, inplace=True)

#
# def getTitle(name):
#     str1 = name.split(',')[1]  # Mr. Owen Harris
#     str2 = str1.split('.')[0]  # Mr
#     # strip() 方法用于移除字符串头尾指定的字符（默认为空格）
#     str3 = str2.strip()
#     return str3
#
# # 存放提取后的特征
# titleDf = pd.DataFrame()
# titleDf['Title'] = full['Name'].map(getTitle)
# title_mapDict = {
#     "Capt": "Officer",
#     "Col": "Officer",
#     "Major": "Officer",
#     "Jonkheer": "Royalty",
#     "Don": "Royalty",
#     "Sir": "Royalty",
#     "Rev": "Officer",
#     "the Countess": "Royalty",
#     "Dona": "Royalty",
#     "Mme": "Mrs",
#     "Mlle": "Miss",
#     "Ms": "Mrs",
#     "Mr": "Mr",
#     "Mrs": "Mrs",
#     "Miss": "Miss",
#     "Master": "Master",
#     "Lady": "Royalty"
# }
# titleDf['Title'] = titleDf['Title'].map(title_mapDict)
# full = pd.concat([full, titleDf], axis=1)
# full.drop('Name', axis=1, inplace=True)

# full.info()

full_X = pd.concat([  # 头衔
                    pclassDf,  # 客舱等级
                    full['Fare'],  # 船票价格
                    embarkedDf,  # 登船港口
                    full['Sex'],  # 性别
                    full['Survived']
                    ], axis=1)

sourceRow=891
source_X = full_X.loc[0:sourceRow - 1, :]
source_y = full_X.loc[0:sourceRow - 1, 'Survived']
pred_X = full.loc[sourceRow:, :]

from sklearn.model_selection import train_test_split
train_X, test_X, train_y, test_y = train_test_split(source_X, source_y)

from sklearn.ensemble import GradientBoostingClassifier
model = GradientBoostingClassifier()
model.fit(train_X, train_y)

pred_Y = model.predict(pred_X)
pred_Y = pred_Y.astype(int)
# 乘客id
passenger_id = full.loc[sourceRow:, 'PassengerId']
# 数据框：乘客id，预测生存情况的值
predDf = pd.DataFrame(
    {'PassengerId': passenger_id,
     'Survived': pred_Y})
predDf.to_csv('titanic_pred.csv', index=False)
