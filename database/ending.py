import chess
import chess.engine
import numpy as np
'''
TODO: sprawdzać jakim kolorem gra komputer/
        sprawdzać czy roszady są możliwe/
            przekonwertować ruch ze stokfisza na ruch w formacie który pozostały program przyjmuje/
                    wyslac tablice/stockfisha na githuba naszego
'''
def matrix_to_fen(position_matrix):
    """
    Konwertuje macierz 8x8 na FEN (Forsyth-Edwards Notation).
    """
    piece_mapping = {
        0: '.',
        1: 'P',  # Biały pionek
        2: 'R',  # Biała wieża
        3: 'N',  # Biały skoczek
        4: 'B',  # Biały goniec
        5: 'Q',  # Biała królowa
        6: 'K',  # Biały król (bez możliwości roszady)
        7: 'K',  # Biały król (z możliwością roszady)
        8: 'R',  # Biała wieża (nie wykonała ruchu)
        -1: 'p',  # Czarny pionek
        -2: 'r',  # Czarna wieża
        -3: 'n',  # Czarny skoczek
        -4: 'b',  # Czarny goniec
        -5: 'q',  # Czarna królowa
        -6: 'k',  # Czarny król (bez możliwości roszady)
        -7: 'k',  # Czarny król (z możliwością roszady)
        -8: 'r'   # Czarna wieża (nie wykonała ruchu)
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

def find_best_move(position_matrix):
    """
    Znajduje najlepszy ruch dla danej pozycji na planszy za pomocą Stockfisha.
    """
    # Konwertuj macierz na FEN
    fen = matrix_to_fen(position_matrix)
    print(fen)
    # Inicjalizuj planszę szachową i ustaw pozycję z FEN
    board = chess.Board(fen=fen)


    # Ścieżka do silnika Stockfish
    stockfish_path = 'tablica_zamknienc.exe'  # Zastąp właściwą ścieżką

    # Otwórz silnik Stockfish
    with chess.engine.SimpleEngine.popen_uci(stockfish_path) as engine:
        # Wysyłaj zapytania do silnika, na przykład o najlepszy ruch
        result = engine.play(board, chess.engine.Limit(time=1.0))  # Ograniczenie czasu na jedną sekundę

        # Zwróć najlepszy ruch
        return result.move.uci()

# Przykład użycia
initial_position = np.array([
    [2, 3, 4, 6, 5, 4, 3, 2],
    [1, 1, 1, 1, 0, 1, 1, 1],
    [0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 1, 0, 0, 0],
    [0, 0, 0, 0, -1, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0],
    [-1, -1,-1, 0, -1, -1, -1, -1],
    [-2, -3, -4, -6, -5, -4, -3, -2]
])

best_move = find_best_move(initial_position)
print("Najlepszy ruch:", best_move) # musze przenkonwertować ruch z formatu tablicy na taki jaki gluwny program przyjmuje
