# TODO ALL MAREK MROWKA
#folder z polikami https://drive.google.com/file/d/1mlQjLq4OLAIdWM_IdVqMbibSJCnNIAK-/view?usp=drive_link
# TODO ALL KUBA MIESZCZAK
import pandas as pd
import numpy as np
from tensorflow import keras
from tensorflow.keras import models

def convert_to_numbers(board): #converts from [R,q,p] to [2, -1 ,3]
    plansza=[]
    wiersz=[]
    str_num={"k":-6,
            "q":-5,
            "b":-4,
            "n":-3,
            "r":-2,
            "p":-1,
            ".":0,
            "P":1,
            "R":2,
            "N":3,
            "B":4,
            "Q":5,
            "K":6}
    for elem in str(board):
        if elem!=" " and elem !='\n':
            wiersz.append(str_num[elem])
            if len(wiersz)==8:
                plansza.append(wiersz)
                wiersz=[]
    return plansza

def get_data(path='Dataset_puzzle_2M.csv'):
    new_data=pd.read_csv(path)
    x_train=[]
    y_train=[]
    for id, _ in enumerate(range(new_data.shape[0])):
        #we need to fix matrix, while saving it changes type to string 
        lista=new_data["moves"][id].split(" ")
        fixed_matrix=[]
        help_matrix=[]

        for number in lista:
            number=number.replace("[","").replace("]","").replace(",","")
            help_matrix.append(int(number))
            if len(help_matrix)==8:
                fixed_matrix.append(help_matrix)
                help_matrix=[]
                
        x_train.append(fixed_matrix)
        y_train.append(new_data["scores"][id])
    return np.array(x_train), np.array(y_train)#,dtype="uint8") 

# x_train, y_train=get_data()

# Funkcja tworzy i zwraca siec z przeslanego pliku z parametrami nauczonej sieci, zwraca siec
def create_network():
    model = keras.Sequential([
        keras.layers.Flatten(input_shape=(8, 8)),
        keras.layers.Dense(256, activation='relu'),
        keras.layers.Dense(512, activation='relu'),
        keras.layers.Dense(512, activation='relu'),
        keras.layers.Dense(512, activation='relu'),
        keras.layers.Dense(256, activation='relu'),
        keras.layers.Dense(128, activation='relu'),
        keras.layers.Dense(128, activation='relu'),
        keras.layers.Dense(64, activation='relu'),
        keras.layers.Dense(64, activation='relu'),
        keras.layers.Dense(1)#, activation='sigmoid')
    ])

    model.compile(optimizer='adam',
                loss='mean_squared_error',
                metrics=['accuracy'])
    history=model.fit(x_train, y_train, epochs=50, batch_size=1024)

    model.save('model_puzzle.v3')


# Funkcja zwraca wynik ewaluacji podanej sieci dla podanej pozycji, zwraca float
def evalute_position(position, NN="networks/newtork_position/model.h5"): 
    for row in range(8):
        for col in range(8):
            if position[row][col]==8:
                position[row][col]=2
            if position[row][col]==7:
                position[row][col]=6
            if position[row][col]==-7:
                position[row][col]=-6
            if position[row][col]==-8:
                position[row][col]=-2
    position=np.array(position)
    print(position)
    model = models.load_model(NN)
    return float(model.predict(position.reshape(-1,8,8),verbose = 0))


#evalute_position(x_train[0]) # Test(można odpalić)
