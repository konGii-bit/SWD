# TODO ALL WIKTOR MISKOWIEC
import os
import numpy as np


# DONE
def read_algorithm_values():
    file_path = os.path.join("..", "database", "algorithm_settings")
    param = []
    with open(file_path, "r") as file:
        i = 0
        for line in file:
            if i == 0:
                i += 1  
                continue
            if i == 3:
                a,b,c = line.split(',')
                param.append([float(a), float(b), float(c)])
                i += 1
                continue
            param.append(float(line))
            i += 1
    res = [param[2], param[0], param[1], param[3]]
    return res


# DONE
def point_filter(move_ranking):
    # move_ranking zawiera liste [pozycja, ocena]
    # ocena ma od 1 do 3 elementów
    # uzupelniam brakujace pozycje na podstawie istniejacych z mnoznikiem 0.7
    n = len(move_ranking)
    for i in range(n):
        move = move_ranking[i]
        if len(move) == 2: move_ranking[i].append(0.7*move[1])
        else: move_ranking[i][2] /= 100
        if len(move) == 3: move_ranking[i].append(0.35*(move[1] + move[2]))
        else: move_ranking[i][3] /= 100

    return move_ranking


#DONE
def topsis(move_ranking, w):
    # move_ranking  zawiera liste [pozycja, ocena]
    # kazda ocena ma 3 elementy
    # wektor wag ukreslony w pliku tekstowym
    x = []
    for i in range(len(move_ranking)):
        x.append(move_ranking[i][1:])

    x = np.array(x)
    m,n = x.shape
    r = np.empty((m,n), dtype='float')

    for i in range(m):
        for j in range(n):
            s = np.sum(x[:, j]**2)
            v = x[i][j]/ np.sqrt(s)
            r[i][j] = v * (w[j]/np.sum(w))

    v_min = np.empty(n, dtype='float')
    v_mx = np.empty(n, dtype='float')
    for i in range(n):
        v_min[i] = min(r[:, i])
        v_mx[i] = max(r[:, i])
    di_min = np.empty(m, dtype='float')
    di_mx = np.empty(m, dtype='float')

    for i in range(m):
        s1 = 0
        s2 = 0
        for j in range(n):
            s1 += (r[i][j] - v_min[j]) ** 2
            s2 += (r[i][j] - v_mx[j]) ** 2
        di_min[i] = s1
        di_mx[i] = s2
    ci = di_mx / (di_mx + di_min)
    inx = np.argmin(ci)
    pos = move_ranking[inx][0]
    return pos


def spcs(move_ranking, weights):
    # move_ranking  zawiera liste [pozycja, ocena]
    # kazda ocena ma 3 elementy
    # wektor wag ukreslony w pliku tekstowym
    pass