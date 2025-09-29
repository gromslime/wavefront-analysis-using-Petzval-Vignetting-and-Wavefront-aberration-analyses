import matplotlib.pyplot as plt
import numpy as np
R0 = 20
F = 250
plt.plot([0,0], [-R0, R0])
plt.plot([F, F], [-100, 100])
plt.axis('scaled')
alpha = -np.radians(1300/3600)
xd = F*np.tan(2*alpha)
plt.plot([0,F], [0, xd])

for i in range(-20, 20):
    R = i
    F = 250

    Xef = F * np.sin(2* alpha)
    plt.plot([0, F], [Xef, Xef], 'k--')
    xdd = (F*np.sin(2*alpha) - R)/np.cos(2*alpha) + R

    plt.plot([0, F], [R,xdd], 'k-')

    


plt.show()