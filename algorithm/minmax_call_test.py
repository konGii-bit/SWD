import minmax_call as mmc



if __name__ == "__main__":

    position = [[-8, -3, -4, -5, -7, -4, -3, -8],
            [-1, -1, -1, -1, -1, -1, -1, -1],
            [0, 0, 0, 0, 0, 0, 0, 0],
            [0, 0, 0, 0, 0, 0, 0, 0],
            [0, 0, 0, 0, 0, 0, 0, 0],
            [0, 0, 0, 0, 0, 0, 0, 0],
            [1, 1, 1, 1, 1, 1, 1, 1],
            [8, 3, 4, 5, 7, 4, 3, 8]]


    max_depth = 2

    print(mmc.call_minmax(position, max_depth))