# TODO NOTHING
import database.opening as op
import database.ending as ed
import networks.newtork_position as nnpos
import networks.network_puzzle as nnpuz
import algorithm.decision as decision
import algorithm.minmax_call as minmax
import time


def calculate_move(position, weights, max_time, depth, decision_alg=1):
    if op.in_in_theory(position): return op.get_move_from_theory(position)
    if ed.in_in_theory(position): return ed.get_move_from_theory(position)

    move_ranking = minmax.call_minmax(position, depth)
    i = 0
    start = time.time()
    while time.time() - start < max_time:
        pos = move_ranking[i][0]
        minmax_score = move_ranking[i][1]
        move_ranking[i] = [pos, minmax_score, nnpos.evalute_position(pos), nnpuz.evalute_position(pos)]
        i = i + 1

    move_ranking = decision.point_filter(move_ranking)
    if decision_alg == 1:
        pos = decision.topsis(move_ranking, weights)
    if decision_alg == 2:
        pos = decision.spcs(move_ranking, weights)

    return pos


def run_move_calculation(position):
    weights, max_time, decision_alg, depth = [[0.7, 0.2, 0.1], 10, 1, 2]
    move = calculate_move(position, weights, max_time, depth, decision_alg)
    return move


position = [[-8, -3, -4, -5, -7, -4, -3, -8],
            [-1, -1, -1, -1, 0, -1, -1, -1],
            [0, 0, 0, 0, 0, 0, 0, 0],
            [0, 0, 0, 0, -1, 0, 0, 0],
            [0, 0, 0, 0, 0, 0, 0, 0],
            [0, 0, 0, 0, 0, 0, 0, 0],
            [1, 1, 1, 1, 1, 1, 1, 1],
            [8, 3, 4, 5, 7, 4, 3, 8]]



print(run_move_calculation(position))