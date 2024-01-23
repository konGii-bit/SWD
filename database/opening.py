import requests

def get_uci(prev, aft, uci=''):
    fields = {0: 'a', 1: 'b', 2: 'c', 3: 'd', 4: 'e', 5: 'f', 6: 'g', 7: 'h'}
    move1 = ''
    move2 = ''
    f = 8
    for i in range(len(prev)):
        for j in range(len(prev[i])):
            if prev[i][j] != aft[i][j]:
                if aft[i][j] == '0':
                    move1 = fields[j] + str(f)
                else:
                    move2 = fields[j] + str(f)
        f -= 1
    if uci:
        return uci + ',' + move1 + move2
    return move1 + move2

def in_in_theory(prev, move, uci =''):
    try:
        uci = get_uci(prev, move, uci)
        moves = requests.get(f"https://explorer.lichess.ovh/masters?play={uci}").json()
        if moves['moves']:
            return True
    except:
        return False


def get_move_from_theory(prev, move, uci=''):
    new_move = move
    decode = {'a': 0, 'b': 1, 'c': 2, 'd': 3, 'e': 4, 'f': 5, 'g': 6, 'h': 7}
    number_mapping = {1: 7, 2: 6, 3: 5, 4: 4, 5: 3, 6: 2, 7: 1, 8: 0}
    uci = get_uci(prev, move, uci)
    turn = uci.count(',')
    side = ''
    other_side = ''
    if turn % 2 == 0:
        side = 'white'
        other_side = 'black'
    else:
        side = 'black'
        other_side = 'white'
    
    moves = requests.get(f"https://explorer.lichess.ovh/masters?play={uci}").json()
    wr = 0
    best_move = ''
    for m in moves['moves']:
        if m[side] != 0 and m[other_side] != 0:
            if m[side] / m[other_side] > wr:
                wr = m[side] / m[other_side]
                best_move = m['uci']
    temp = new_move[number_mapping[int(best_move[1])]][decode[best_move[0]]]
    new_move[number_mapping[int(best_move[1])]][decode[best_move[0]]] = '0'
    new_move[number_mapping[int(best_move[3])]][decode[best_move[2]]] = temp
    return new_move, uci
