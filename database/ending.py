import chess
import chess.engine
import numpy as np


# TODO ALL DAMIAN MATUSZ

# Funckja sprawdza czy pozycja (po rucuhu) jest w teorii, zwraca bool
def in_in_theory(position):
    """
   Sprawdza, czy w macierzy jest 7 lub mniej niezerowych elementów czyli jest w teorii zamknięcia
   """
    position = np.matrix(position)
    flattened_matrix = np.ndarray.flatten(position)
    non_zero_count = np.count_nonzero(flattened_matrix)

    return non_zero_count <= 7


# Funkcja sprawdza nowa pozycje - po ruchu z teorii, zwraca position
def get_move_from_theory(position):
    # Konwertuj macierz na FEN
    fen = matrix_to_fen(position)
    print(fen)
    # Inicjalizuj planszę szachową i ustaw pozycję z FEN
    board = chess.Board(fen=fen)

    # Ścieżka do silnika Stockfish
    stockfish_path = 'tablica_zamknienc.exe'  # Zastąp właściwą ścieżką

    # Otwórz silnik Stockfish
    with chess.engine.SimpleEngine.popen_uci(stockfish_path) as engine:
        # Znajdź najlepszy ruch
        result = engine.play(board, chess.engine.Limit(time=1.0))  # Ograniczenie czasu na jedną sekundę

        # Wykonaj ruch na planszy
        board.push(result.move)

    # Aktualizuj macierz pozycji
    updated_position_matrix = np.zeros((8, 8), dtype=int)
    for square, piece in board.piece_map().items():
        rank, file = chess.square_rank(square), chess.square_file(square)

        updated_position_matrix[rank][file] = piece.piece_type * (1 if piece.color == chess.BLACK else -1)
    for i in range(0,8):
        for j in range(0,8):
            if updated_position_matrix[i][j] == 4:
                updated_position_matrix[i][j] = 2
            elif updated_position_matrix[i][j] == 2:
                updated_position_matrix[i][j] = 3
            elif updated_position_matrix[i][j] == 3:
                updated_position_matrix[i][j] = 4
            elif updated_position_matrix[i][j] == -4:
                updated_position_matrix[i][j] = -2
            elif updated_position_matrix[i][j] == -2:
                updated_position_matrix[i][j] = -3
            elif updated_position_matrix[i][j] == -3:
                updated_position_matrix[i][j] = -4
    return updated_position_matrix


def matrix_to_fen(position_matrix):
    """
    Konwertuje macierz 8x8 na FEN (Forsyth-Edwards Notation).
    """
    piece_mapping = {
        0: '.',
        -1: 'P',
        -2: 'R',
        -3: 'N',
        -4: 'B',
        -5: 'Q',
        -6: 'K',
        -7: 'K',
        -8: 'R',
        1: 'p',
        2: 'r',
        3: 'n',
        4: 'b',
        5: 'q',
        6: 'k',
        7: 'k',
        8: 'r'
    }

    fen_parts = []
    for row in reversed(position_matrix):
        fen_row = ''
        empty_count = 0

        for piece in row:
            if piece == 0:
                empty_count += 1
            else:
                if empty_count > 0:
                    fen_row += str(empty_count)
                    empty_count = 0
                fen_row += piece_mapping[piece]

        if empty_count > 0:
            fen_row += str(empty_count)

        fen_parts.append(fen_row)

    fen = '/'.join(fen_parts)

    # Dodaj informacje o kolorze i możliwościach ruchu
    fen += ' w - - 0 1'  # Zawsze zaczynamy od danych dla czarnych(tych na goze planszy)

    return fen
'''
# Przykład użycia 
initial_position = np.array([
 [-8, -3, -4, -5, -7, -4, -3, -8],
 [-1, -1, -1, -1,  -1, -1, -1, -1],
 [ 0,  0  ,0,  0  ,0,  0  ,0,  0],
 [ 0 , 0  ,0 , 0  ,0 , 0  ,0 , 0],
 [ 0  ,0  ,0  ,0  ,0  ,0  ,0  ,0],
 [ 0  ,0  ,0  ,0  ,0  ,0  ,0,  0],
 [ 1  ,1 , 1  ,1 , 1  ,1 , 1 , 1],
 [ 8  ,3,  4  ,5,  7  ,4,  3  ,8]
])

# Pobierz zaktualizowaną pozycję po wykonaniu ruchu
updated_position = get_move_from_theory(initial_position)

print("Początkowa pozycja:")
print(initial_position)

print("\nZaktualizowana pozycja po ruchu:")
print(updated_position)
'''
