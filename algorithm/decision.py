# TODO ALL WIKTOR MISKOWIEC
import os
import numpy as np


# DONE
def read_algorithm_values():
    file_path = os.path.join("database", "algorithm_settings")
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

##################################
#          TOPSIS
##################################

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


#######################################
# SFCP
#######################################
def ul_find(u, l):
    # wyznaczanie punktow uj i lj
    k = len(u)
    uj = []
    lj = []
    uj.append(u)
    lj.append(l)

    for j in range(k-1):
        d = []
        for i in range(k):
            d.append((uj[j][i] - lj[j][i]) / 2)
        d.sort()

        uj.append([0 for i in range(k)])
        lj.append([0 for i in range(k)])
        for i in range(k):
            if i+1 <= j:
                uj[j+1][i] = uj[j][i]
                lj[j+1][i] = lj[j][i]
            else:
                uj[j+1][i] = uj[j][i] - d[j]
                lj[j+1][i] = lj[j][i] + d[j]
    return uj, lj


def order_ul(u, l):
    # porzadkuje uj, lj
    U = l + u[::-1]
    return U

def distance_point_line(u, a, b):
    # Przekształć punkty na wektory
    u = np.array(u)
    a = np.array(a)
    b = np.array(b)

    # Wektor odcinka ab
    ab = b - a

    # Wektor u-a
    ua = u - a

    # Proekcja wektora u-a na wektor ab
    projection = np.dot(ua, ab) / np.dot(ab, ab) * ab
    projection_point = a + projection
    dim = len(projection_point)
    flag = True
    for i in range(dim):
        if projection_point[i] < b[i]: flag = False
    if flag: return b

    flag = True
    for i in range(dim):
        if projection_point[i] > a[i]: flag = False
    if flag: return a

    return projection_point

def L_inf(x, y, path):
    # norma czebyszewa dla rzutu znormalizowana do 0 1
    l = path[0]
    u = path[-1]

    n = len(x)
    mx = np.abs(x[0] - y[0]) / (u[0] - l[0])
    for i in range(n):
        d = np.abs(x[i] - y[i]) / (u[i] - l[i])
        if d > mx: mx = d
    return mx

def distance_point_path(u, path):
    # znajduje dystans d(u, path)
    n = len(path)
    p_optimal = []
    d_optimal = []
    
    for i in range(n-1):
        A = path[i]
        B = path[i+1]
        p = distance_point_line(u, A, B)
        d = L_inf(u, p, path)
        p_optimal.append(p)
        d_optimal.append(d)

    mx = d_optimal[0]
    inx = 0
    for i in range(n-1):
        if (d_optimal[i] < mx): mx, inx = d_optimal[i], i
    d = mx
    p = p_optimal[inx]
    return d, p



def integrate_path(path, x):
    def d(a,b):
        d = len(a)
        s = 0
        for i in range(d):
            s += (a[i]-b[i])**2
        return s**0.5

    total = 0
    partial = 0
    n = len(path)
    flag = True
    dim = len(x)
    for i in range(n-1):
        reached = True
        u = path[i]
        l = path[i+1]
        s = d(u,l)
        total += s
        for j in range(dim):
            if not (u[j] <= x[j] <= l[j]): reached = False
        if reached:
            partial += d(u,x)
            flag = False
        if flag: partial += s

    return partial/total


def score_point(U, L, p):
    score = 0
    for u in U:
        for l in L:
            dim = len(p)
            flag = True
            for i in range(dim):
                if not (l[i] <= p[i] <= u[i]): flag = False
            if flag:
                res = ul_find(u,l)
                res = order_ul(*res)
                d, c = distance_point_path(p, res)
                score += integrate_path(res, c) - d # maksymalizacja drogi z minimalizacja odleglosci
    return score


def check_overkill_status(point):
    d = len(point)
    for i in range(d):
        if point[i] > 5: return True


def score_points(U, L, points):
    for point in points:
        if check_overkill_status(point): return points.index(point)
    scores = []
    for point in points:
        scores.append(score_point(U,L,point))
    return scores.index(max(scores))

def run_sfcp(points):
    L = [[-10,-10,-10]]
    U = [[10,10,10]]
    return score_points(U, L, points)

def spcs(move_ranking):
    print("SPCS")
    # move_ranking  zawiera liste [pozycja, ocena]
    # kazda ocena ma 3 elementy
    x = []
    for i in range(len(move_ranking)):
        x.append(move_ranking[i][1:])
    x = np.array(x)

    inx = run_sfcp(x)
    pos = move_ranking[inx][0]
    return pos