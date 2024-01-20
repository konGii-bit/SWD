# TODO ALL BARTOSZ MLYNARSKI

# Wywoluje algorytm minmax dla danej pozycji, zwraca wynik - ranking ruchow w postaci: listy par [pozycja po ruchu, wynik]



import subprocess



'''
Format planszy do szachów (zmienna position):

Macierz o wymiarach 8x8 z wartościami oznaczającymi:

0 - puste pole
1 - pionek
2 - wieża
3 - koń
4 - goniec
5 - królowa
6 - król bez możliwości roszady
7 - król z możliwością roszady
8 - wieża, która nei wykonała ruchu (ma potencjał wykonania roszady)

Figury nasze są oznaczone wartościami dodatnimi i zaczynają 
grę od pozycji dolnej macierzy, a figury przeciwnika są 
oznaczone wartościami ujemnymi i zaczynają grę od pozycji 
górnej macierzy.
'''



def call_minmax(position, max_depth):

    '''
    Funkcja wywołująca funkcję minmax.c w jezyku python oraz
    zwracajaca wynik dzialania funkcji minmax.

    Parametry:

        position - aktualny stan na planszy szachowej
        max_depth - glebokosc szukania najlepszego ruchu

    Wynik:

        mark - ocena jakosci danego ruchu
        board - plansza szachowa z nowo wykonanym ruchem
    '''



    # Kompilacja pliku minmax.c oraz uruchomienie go

    compile_command = ["gcc", "-o", "MinMax", "algorithm/minmax.c"]
    run_minmax = ["MinMax", str(position), str(max_depth)]

    subprocess.run(compile_command, shell=True, capture_output=True, text=True)
    process = subprocess.Popen(run_minmax, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    output, error = process.communicate()

    # Przepisanie wyniku funkcji minmax.c do zmiennych board oraz mark

    lst = []
    i = 0

    while i < len(output):
        
        permit = False
        element = []

        while output[i] != "[":
            i += 1 

            if i == len(output):
                permit = True
                break

        if permit:
            break

        if output[i] == "[":
            j = i + 1

            while output[j] != "]":
                j += 1

            element.append(int(output[i + 1 : j]))
            i = j + 1

        board = [[0 for _ in range(8)] for _ in range(8)]
        row = 0
        col = 0

        if output[i] == "{":

            while 1:

                j = i + 1

                while output[j] != "(" and output[j] != "}":
                    j += 1

                if output[j] == "}":
                    break

                k = j + 1

                while 1:
                    
                    while output[k] != "|" and output[k] != ")":
                        k += 1

                    if output[k] == "|":
                        board[row][col] = int(output[j + 1 : k])
                        j = k
                        k += 1
                        col += 1

                    if output[k] == ")":
                        board[row][col] = int(output[j + 1 : k])
                        i = k
                        row += 1
                        col = 0
                        break
        
        element.append(board)
        element.reverse()
        lst.append(element)



    # board = [[0 for _ in range(8)] for _ in range(8)]
    # mark = ""
    # mark_status = False

    # minus = False
    # row = 0
    # col = -1
    # free = False

    # for elem in output:

    #     if not mark_status:
    #         if elem == "\n":
    #             mark_status = True
    #             continue
    #         mark += elem
    #         continue

    #     if elem == " " and free == False:
    #         col += 1
    #         free = True
    #         continue
        
    #     free = False

    #     if elem == " ":
    #         continue

    #     if elem == "\n":
    #         row += 1
    #         col = -1
    #         continue

    #     if elem == "-":
    #         minus = True
    #         continue

    #     if not minus:
    #         board[row][col] = int(elem)
    #     else:
    #         board[row][col] = -int(elem)
    #         minus = False
        
    # try:
    #     mark = int(mark)
    # except:
    #     pass



    # Zwrócenie wyników funkcji

    return lst