import matplotlib.pyplot as plt
import numpy as np
import os

main_path = os.path.dirname(__file__)
dir_list = os.listdir(main_path)

for i in dir_list: 
    if ".txt" in i: 
        path_to = os.path.join(main_path, i)

        X = np.array([])
        Y = np.array([])

        with open(path_to, 'r')  as f: 
            l = f.readlines()
            for i in l: 
                l_split = i.split(" ") 
                x = float(l_split[0])
                y = float(l_split[1]) 
                X = np.append(X, x)
                Y = np.append(Y, y)
                
        Y = X + Y
        c1,c0 = np.polyfit(Y,X, 1)
        Y = c1*Y + c0
        plt.plot(X, X - Y)
plt.ylim([-0.4,0.4])
plt.title("С учетом поверхности Пецваля")
plt.grid()
plt.show()