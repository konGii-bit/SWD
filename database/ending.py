import chess
import chess.engine
import numpy as np


# TODO ALL DAMIAN MATUSZ

# Funckja sprawdza czy pozycja (po rucuhu) jest w teorii, zwraca bool
def in_in_theory(position):
    """
   Sprawdza, czy w macierzy jest 7 lub mniej niezerowych elementów czyli jest w teorii zamknięcia
   """


    flattened_matrix = np.matrix.flatten(position)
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

        updated_position_matrix[rank][file] = piece.piece_type * (-1 if piece.color == chess.BLACK else 1)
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
        -1: 'p',  # Czarny pionek
        -2: 'r',  # Czarna wieża
        -3: 'n',  # Czarny skoczek
        -4: 'b',  # Czarny goniec
        -5: 'q',  # Czarna królowa
        -6: 'k',  # Czarny król (bez możliwości roszady)
        -7: 'k',  # Czarny król (z możliwością roszady)
        -8: 'r',  # Czarna wieża (nie wykonała ruchu)
        1: 'P',  # Biały pionek
        2: 'R',  # Biała wieża
        3: 'N',  # Biały skoczek
        4: 'B',  # Biały goniec
        5: 'Q',  # Biała królowa
        6: 'K',  # Biały król (bez możliwości roszady)
        7: 'K',  # Biały król (z możliwością roszady)
        8: 'R'   # Biała wieża (nie wykonała ruchu)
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
    [2, 3, 4, 6, 5, 4, 3, 2],
    [1, 1, 1, 1, 1, 1, 1, 1],
    [0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0,-1, 0, 0, 0, 0],
    [-1, -1, -1, 0, -1, -1, -1, -1],
    [-2, -3, -4, -6, -5, -4, -3, -2]
])

# Pobierz zaktualizowaną pozycję po wykonaniu ruchu
updated_position = get_move_from_theory(initial_position)

print("Początkowa pozycja:")
print(initial_position)

print("\nZaktualizowana pozycja po ruchu:")
print(updated_position)
'''
