// TODO ALL BARTOSZ MLYNARSKI - opis w minmax_call



#include <stdio.h>
#include <stdlib.h>



//Deklaracja funkcji uzywanych w algorytmie, opis w poszczegolnych funkcjach

int minmax(int** position, int max_depth, int is_maximizing);
int figure_moves(int** position, int player, int row, int col, int max_depth, int is_maximizing, int first_move, int* ptr_actually_move, int* ptr_actually_new_figure, int* ptr_number_of_moves, long int* ptr_actually_marks, int ptr_actually_moves[50][4], int* ptr_actually_figures);
int check_king(int** position, int player);
int best_move(int** position, int max_depth, int moves[200][4], long int marks[200], int figures[200], int* number_moves);



// Deklaracja zmiennej globalnej nadajaca wartosci poszczegolnym figurom o danych indeksach

long int points[9] = {0, 1, 5, 3, 3, 9, 999999, 999999, 5};



// Glowna funkcja programu
int main(int argc, char *argv[])
{
    // Wyswietlenie komunikatu o wprowadzeniu nieprawidlowej liczby danych

    /*
    if (argc != 3)
    {
        printf("Uzycie: %s <position> <max_depth>\n", argv[0]);
        printf("ERROR: Nieprawidlowa liczba argumentow\n");
        return 1;
    }
    */



    /*
    Funkcja main przyjmujaca argumenty z pliku minmax_call.py
    napisanej w jezyku python, tlumaczaca te zmienne oraz przepisywujaca
    ich wartosci do zmiennej max_depth oraz tablicy dynamicznej position,
    zwracajaca poprzez funkcji printf() oceny jakosci danego ruchu oraz
    planszy z nowo wykonanym ruchem.

    Parametry:

        position - aktualny stan na planszy szachowej
        max_depth - glebokosc szukania najlepszego ruchu

    Wynik:

        mark - ocena jakosci danego ruchu
        board - plansza szachowa z nowo wykonanym ruchem
    */



    // Definicje zmiennych przyjmujacych parametry funkcji

    char* position = argv[1];
    int max_depth = atoi(argv[2]);


    // Zdefiniowanie tablicy dynamicznej do przepisania parametru
    // position oraz alokacja pamieci

    int** board = (int **)calloc(8, sizeof(int*));

    if (board == NULL)
    {
        return 1;
    }

    for (size_t i = 0; i < 8; ++i)
    {
        board[i] = (int *)calloc(8, sizeof(int));

        if (board[i] == NULL)
        {
            for (size_t j = 0; j < i; ++j)
            {
                free(board[j]);
            }

            free(board);

            return 1;
        }
    }



    // Przepisywanie parametru position do tablicy
    // dynamicznej board

    int row = 0;
    int col = 0;
    int minus = 0;

    for (size_t i = 0; position[i] != '\0'; ++i)
    {
        if (position[i] == '[') {col = 0; continue; }
        if (position[i] == ' ') {continue; }
        if (position[i] == ']') {++row; col = 0; continue; }
        if (position[i] == ',') {++col; continue; }
        if (position[i] == '-') {minus = 1; continue; }

        if (minus == 0) {board[row][col] = (int)position[i] - 48; }
        else {board[row][col] = -((int)position[i] - 48); minus = 0; }
    }



    // Wywolanie funkcji z algorytmem minmax

    long int mark = 0;

    int moves[200][4];
    long int marks[200];
    int figures[200];
    int number_moves = 0;

    int previous_figure = 0;
    int permit_king = 0;
    int permit_tower = 0;

    mark = best_move(board, max_depth, moves, marks, figures, &number_moves);



    /*
    // Zwrocenie wynikow dzialania funkcji za pomoca funkcji printf()

    printf("%d\n", mark);

    for (size_t i = 0; i < 8; ++i)
    {
        for (size_t j = 0; j < 8; ++j)
        {
            if (board[i][j] < 0) {printf(" %d", board[i][j]); }
            else {printf("  %d", board[i][j]); }
        }
        printf("\n");
    }
    */



    for (size_t i = 0; i < number_moves; ++i)
    {
        printf("[%d]", marks[i]);

        if (moves[i][0] >= 0 && moves[i][1] >= 0 && moves[i][2] >= 0 && moves[i][3] >= 0)
        {
            if (moves[i][0] < 8 && moves[i][1] < 8 && moves[i][2] < 8 && moves[i][3] < 8)
            {
                if (moves[i][2] == 0 && board[moves[i][0]][moves[i][1]] == 1)
                {
                    previous_figure = board[moves[i][2]][moves[i][3]];
                    board[moves[i][2]][moves[i][3]] = figures[i];
                    board[moves[i][0]][moves[i][1]] = 0;
                }
                else
                {
                    if (board[moves[i][0]][moves[i][1]] == 7) {board[moves[i][0]][moves[i][1]] = 6; permit_king = 1; }
                    if (board[moves[i][0]][moves[i][1]] == 8) {board[moves[i][0]][moves[i][1]] = 2; permit_tower = 1; }

                    previous_figure = board[moves[i][2]][moves[i][3]];
                    board[moves[i][2]][moves[i][3]] = board[moves[i][0]][moves[i][1]];
                    board[moves[i][0]][moves[i][1]] = 0;
                }
            }
        }

        printf("{");

        for (size_t k = 0; k < 8; ++k)
        {
            printf("(");

            for (size_t m = 0; m < 8; ++m)
            {
                if (board[k][m] < 0) {printf("%d", board[k][m]); }
                else {printf("%d", board[k][m]); }

                if (m < 7) {printf("|"); }
            }

            printf(")");
        }

        printf("}");

        if (moves[i][0] >= 0 && moves[i][1] >= 0 && moves[i][2] >= 0 && moves[i][3] >= 0)
        {
            if (moves[i][0] < 8 && moves[i][1] < 8 && moves[i][2] < 8 && moves[i][3] < 8)
            {
                if (moves[i][2] == 0 && board[moves[i][0]][moves[i][1]] == 1)
                {
                    board[moves[i][0]][moves[i][1]] = board[moves[i][2]][moves[i][3]];
                    board[moves[i][2]][moves[i][3]] = previous_figure;
                }
                else
                {
                    board[moves[i][0]][moves[i][1]] = board[moves[i][2]][moves[i][3]];
                    board[moves[i][2]][moves[i][3]] = previous_figure;

                    if (permit_king == 1) {board[moves[i][0]][moves[i][1]] = 7; permit_king = 0; }
                    if (permit_tower == 1) {board[moves[i][0]][moves[i][1]] = 8; permit_tower = 0; }
                }
            }
        }
    }



    // Zwolnienie zaalokowanej pamieci

    for (size_t i = 0; i < 8; ++i)
    {
        free(board[i]);
    }

    free(board);



    return 0;
}



// Funkcja definiujaca ruchy poszczegolnych figur w szachach, jest czescia algorytmu minmax oraz dziala rekurencyjnie razem z funkcja minmax()

int figure_moves(int** position, int player, int row, int col, int max_depth, int is_maximizing, int first_move, int* ptr_actually_move, int* ptr_actually_new_figure, int* ptr_number_of_moves, long int* ptr_actually_marks, int ptr_actually_moves[50][4], int* ptr_actually_figures)
{
    // Deklaracja wszystkich zmiennych potrzebnych w algorytmie

    // Figure - indeks aktualnej figury szachowej
    int figure = position[row][col] * player;

    // Najlepsza ocena znaleziona w tym wykonaniu funkcji
    long int actually_mark;

    // Lista ocen zawierajaca oceny wykonanych wszystkich mozliwych
    // ruchow w tej iteracji

    // Zmienna zawierajaca informacje o indeksie zbitej figury
    int previous_figure = 0;

    // Zmienna sprawdzajaca zezwalanie na wykonywanie ruchow dla figur
    // typu wieza, goniec oraz krolowa, chodzi o to ze figury te nie moga
    // przeskakiwac innych figur i ta zmienna przechowuje informacje o blokowaniu
    // szukania dalszych ruchow
    int move_permit[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    int length_moves = 0;

    // Deklaracja wstepnej oceny w zaleznosci od tego czy maksymalizujemy ocene czy nie
    if (is_maximizing == 1) {actually_mark = -3999999 - max_depth * 100000; }
    else {actually_mark = 3999999 + max_depth * 100000; }

    // Zmienna przechowujaca najlepszy ruch w danej iteracji
    int actually_move[2] = {-1, -1};

    // W wypadku przerobienia pionka na figure tutaj zapisujemy informacje o nowej figurze
    int actually_new_figure = 0;



    // Operacja switch sprawdzajaca wszystkie mozliwe ruchy dla danej figury

    switch (figure)
    {


    // Sprawdzenie wszystkich mozliwych ruchow do wykonania przez pionka

    case 1:

        // Sprawdzenie wykonania ruchu poczatkowego dla pionka o 2 pola

        if (player == 1)
        {
            if (row == 6 && position[5][col] == 0 && position[4][col] == 0)
            {
                position[row][col] = 0;
                position[row - 2][col] = 1;

                if (check_king(position, player) == 0)
                {
                    ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0);
                    ptr_actually_moves[*ptr_number_of_moves][2] = row - 2;
                    ptr_actually_moves[*ptr_number_of_moves][3] = col;
                    ++*ptr_number_of_moves;
                }

                position[row][col] = 1;
                position[row - 2][col] = 0;
            }
        }
        else
        {
            if (row == 1 && position[2][col] == 0 && position[3][col] == 0)
            {
                position[row][col] = 0;
                position[row + 2][col] = -1;

                if (check_king(position, player) == 0)
                {
                    ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1);
                    ++*ptr_number_of_moves;
                }

                position[row][col] = -1;
                position[row + 2][col] = 0;
            }
        }

        if (row - 1 * player >= 0 && row - 1 * player < 8)
        {
            // Sprawdzenie ruchu dla pionka o przejscie 1 pola do przodu

            if (position[row - 1 * player][col] == 0)
            {
                position[row][col] = 0;
                position[row - 1 * player][col] = 1 * player;

                if (row - 1 * player == 0 || row - 1 * player == 7)
                {
                    for (int i = 2; i < 6; ++i)
                    {
                        position[row - 1 * player][col] = i * player;

                        if (check_king(position, player) == 0)
                        {
                            if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[i] - 1; }
                            else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[i] + 1; }

                            if (first_move == 1)
                            {
                                ptr_actually_moves[*ptr_number_of_moves][2] = row - 1;
                                ptr_actually_moves[*ptr_number_of_moves][3] = col;
                                ptr_actually_figures[*ptr_number_of_moves] = i;
                            }

                            ++*ptr_number_of_moves;
                        }
                    }
                }
                else
                {
                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0); }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1); }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row - 1;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col;
                        }

                        ++*ptr_number_of_moves;
                    }
                }

                position[row][col] = 1 * player;
                position[row - 1 * player][col] = 0;
            }

            // Sprawdzenie ruchu dla pionka o bicie figury na jeden skos

            if ((position[row - 1 * player][col - 1] < 0 && player > 0 || position[row - 1 * player][col - 1] > 0 && player < 0) && col - 1 >= 0)
            {
                position[row][col] = 0;
                previous_figure = position[row - 1 * player][col - 1];
                position[row - 1 * player][col - 1] = 1 * player;

                if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                {
                    position[row][col] = 1 * player;
                    position[row - 1 * player][col - 1] = previous_figure;
                    return -999999;
                }

                if (row - 1 * player == 0 || row - 1 * player == 7)
                {
                    for (int i = 2; i < 6; ++i)
                    {
                        position[row - 1 * player][col - 1] = i * player;

                        if (check_king(position, player) == 0)
                        {
                            if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[i] - 1 + points[- previous_figure * player]; }
                            else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[i] + 1 - points[- previous_figure * player]; }

                            if (first_move == 1)
                            {
                                ptr_actually_moves[*ptr_number_of_moves][2] = row - 1;
                                ptr_actually_moves[*ptr_number_of_moves][3] = col - 1;
                                ptr_actually_figures[*ptr_number_of_moves] = i;
                            }

                            ++*ptr_number_of_moves;
                        }
                    }
                }
                else
                {
                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row - 1;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col - 1;
                        }

                        ++*ptr_number_of_moves;
                    }
                }

                position[row][col] = 1 * player;
                position[row - 1 * player][col - 1] = previous_figure;
            }

            // Sprawdzenie ruchu dla pionka o bicie figury na drugi skos

            if ((position[row - 1 * player][col + 1] < 0 && player > 0 || position[row - 1 * player][col + 1] > 0 && player < 0) && col + 1 < 8)
            {
                position[row][col] = 0;
                previous_figure = position[row - 1 * player][col + 1];
                position[row - 1 * player][col + 1] = 1 * player;

                if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                {
                    position[row][col] = 1 * player;
                    position[row - 1 * player][col + 1] = previous_figure;
                    return -999999;
                }

                if (row - 1 * player == 0 || row - 1 * player == 7)
                {
                    for (size_t i = 2; i < 6; ++i)
                    {
                        position[row - 1 * player][col + 1] = i * player;

                        if (check_king(position, player) == 0)
                        {
                            if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[i] - 1 + points[- previous_figure * player]; }
                            else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[i] + 1 - points[- previous_figure * player]; }

                            if (first_move == 1)
                            {
                                ptr_actually_moves[*ptr_number_of_moves][2] = row - 1;
                                ptr_actually_moves[*ptr_number_of_moves][3] = col + 1;
                                ptr_actually_figures[*ptr_number_of_moves] = i;
                            }

                            ++*ptr_number_of_moves;
                        }
                    }
                }
                else
                {
                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        ptr_actually_moves[*ptr_number_of_moves][2] = row - 1 * player;
                        ptr_actually_moves[*ptr_number_of_moves][3] = col + 1;
                        ++*ptr_number_of_moves;
                    }
                }

                position[row][col] = 1 * player;
                position[row - 1 * player][col + 1] = previous_figure;
            }
        }

        break;



    // Sprawdzenie wszystkich mozliwych ruchow dla wiezy bez mozliwosci roszady

    case 2:

        for (int i = 1; i < 8; ++i)
        {
            if (length_moves == 4) {break; }

            if (move_permit[0] == 0)
            {
                if (player == 1)
                {
                    if (row + i >= 8 || position[row + i][col] > 0)
                    {
                        move_permit[0] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (row + i >= 8 || position[row + i][col] < 0)
                    {
                        move_permit[0] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[0] == 0)
                {
                    previous_figure = position[row + i][col];
                    position[row][col] = 0;
                    position[row + i][col] = 2 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 2 * player;
                        position[row + i][col] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row + i;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 2 * player;
                    position[row + i][col] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[0] = -1;
                        ++length_moves;
                    }
                }
            }

            if (move_permit[1] == 0)
            {
                if (player == 1)
                {
                    if (row - i < 0 || position[row - i][col] > 0)
                    {
                        move_permit[1] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (row - i < 0 || position[row - i][col] < 0)
                    {
                        move_permit[1] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[1] == 0)
                {
                    previous_figure = position[row - i][col];
                    position[row][col] = 0;
                    position[row - i][col] = 2 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 2 * player;
                        position[row - i][col] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row - i;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 2 * player;
                    position[row - i][col] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[1] = -1;
                        ++length_moves;
                    }
                }
            }

            if (move_permit[2] == 0)
            {
                if (player == 1)
                {
                    if (col + i >= 8 || position[row][col + i] > 0)
                    {
                        move_permit[2] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (col + i >= 8 || position[row][col + i] < 0)
                    {
                        move_permit[2] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[2] == 0)
                {
                    previous_figure = position[row][col + i];
                    position[row][col] = 0;
                    position[row][col + i] = 2 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 2 * player;
                        position[row][col + i] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col + i;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 2 * player;
                    position[row][col + i] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[2] = -1;
                        ++length_moves;
                    }
                }
            }

            if (move_permit[3] == 0)
            {
                if (player == 1)
                {
                    if (col - i < 0 || position[row][col - i] > 0)
                    {
                        move_permit[3] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (col - i < 0 || position[row][col - i] < 0)
                    {
                        move_permit[3] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[3] == 0)
                {
                    previous_figure = position[row][col - i];
                    position[row][col] = 0;
                    position[row][col - i] = 2 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 2 * player;
                        position[row][col - i] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col - i;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 2 * player;
                    position[row][col - i] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[3] = -1;
                        ++length_moves;
                    }
                }
            }
        }

        break;



    // Sprawdzenie wszystkich mozliwych ruchow dla konia

    case 3:

        for (int k = -1; k <= 1; k = k + 2)
        {
            for (int l = -1; l <= 1; l = l + 2)
            {
                if (row + 1*k < 8 && row + 1*k >= 0 && col + 2*l < 8 && col + 2*l >= 0)
                {
                    if (player == 1)
                    {
                        if (position[row + 1*k][col + 2*l] <= 0)
                        {
                            previous_figure = position[row + 1*k][col + 2*l];
                            position[row][col] = 0;
                            position[row + 1*k][col + 2*l] = 3 * player;

                            if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                            {
                                position[row][col] = 3 * player;
                                position[row + 1*k][col + 2*l] = previous_figure;
                                return -999999;
                            }

                            if (check_king(position, player) == 0)
                            {
                                if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                                else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                                if (first_move == 1)
                                {
                                    ptr_actually_moves[*ptr_number_of_moves][2] = row + 1*k;
                                    ptr_actually_moves[*ptr_number_of_moves][3] = col + 2*l;
                                }

                                ++*ptr_number_of_moves;
                            }

                            position[row][col] = 3 * player;
                            position[row + 1*k][col + 2*l] = previous_figure;
                        }
                    }
                    else
                    {
                        if (position[row + 1*k][col + 2*l] >= 0)
                        {
                            previous_figure = position[row + 1*k][col + 2*l];
                            position[row][col] = 0;
                            position[row + 1*k][col + 2*l] = 3 * player;

                            if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                            {
                                position[row][col] = 3 * player;
                                position[row + 1*k][col + 2*l] = previous_figure;
                                return -999999;
                            }

                            if (check_king(position, player) == 0)
                            {
                                if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                                else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                                if (first_move == 1)
                                {
                                    ptr_actually_moves[*ptr_number_of_moves][2] = row + 1*k;
                                    ptr_actually_moves[*ptr_number_of_moves][3] = col + 2*l;
                                }

                                ++*ptr_number_of_moves;
                            }

                            position[row][col] = 3 * player;
                            position[row + 1*k][col + 2*l] = previous_figure;
                        }
                    }
                }

                if (row + 2*k < 8 && row + 2*k >= 0 && col + 1*l < 8 && col + 1*l >= 0)
                {
                    if (player == 1)
                    {
                        if (position[row + 2*k][col + 1*l] <= 0)
                        {
                            previous_figure = position[row + 2*k][col + 1*l];
                            position[row][col] = 0;
                            position[row + 2*k][col + 1*l] = 3 * player;

                            if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                            {
                                position[row][col] = 3 * player;
                                position[row + 2*k][col + 1*l] = previous_figure;
                                return -999999;
                            }

                            if (check_king(position, player) == 0)
                            {
                                if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                                else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                                if (first_move == 1)
                                {
                                    ptr_actually_moves[*ptr_number_of_moves][2] = row + 2*k;
                                    ptr_actually_moves[*ptr_number_of_moves][3] = col + 1*l;
                                }

                                ++*ptr_number_of_moves;
                            }

                            position[row][col] = 3 * player;
                            position[row + 2*k][col + 1*l] = previous_figure;
                        }
                    }
                    else
                    {
                        if (position[row + 2*k][col + 1*l] >= 0)
                        {
                            previous_figure = position[row + 2*k][col + 1*l];
                            position[row][col] = 0;
                            position[row + 2*k][col + 1*l] = 3 * player;

                            if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                            {
                                position[row][col] = 3 * player;
                                position[row + 2*k][col + 1*l] = previous_figure;
                                return -999999;
                            }

                            if (check_king(position, player) == 0)
                            {
                                if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                                else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                                if (first_move == 1)
                                {
                                    ptr_actually_moves[*ptr_number_of_moves][2] = row + 2*k;
                                    ptr_actually_moves[*ptr_number_of_moves][3] = col + 1*l;
                                }

                                ++*ptr_number_of_moves;
                            }

                            position[row][col] = 3 * player;
                            position[row + 2*k][col + 1*l] = previous_figure;
                        }
                    }
                }
            }
        }

        break;



    // Spradzenie wszystkich mozliwych ruchow dla gonca

    case 4:

        for (int i = 1; i < 8; ++i)
        {
            if (length_moves == 4) {break; }

            if (move_permit[0] == 0)
            {
                if (player == 1)
                {
                    if (row + i >= 8 || col + i >= 8 || position[row + i][col + i] > 0)
                    {
                        move_permit[0] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (row + i >= 8 || col + i >= 8 || position[row + i][col + i] < 0)
                    {
                        move_permit[0] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[0] == 0)
                {
                    previous_figure = position[row + i][col + i];
                    position[row][col] = 0;
                    position[row + i][col + i] = 4 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 4 * player;
                        position[row + i][col + i] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row + i;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col + i;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 4 * player;
                    position[row + i][col + i] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[0] = -1;
                        ++length_moves;
                    }
                }
            }

            if (move_permit[1] == 0)
            {
                if (player == 1)
                {
                    if (row - i < 0 || col - i < 0 || position[row - i][col - i] > 0)
                    {
                        move_permit[1] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (row - i < 0 || col - i < 0 || position[row - i][col - i] < 0)
                    {
                        move_permit[1] = -1;
                        ++length_moves;
                    }
                }


                if (move_permit[1] == 0)
                {
                    previous_figure = position[row - i][col - i];
                    position[row][col] = 0;
                    position[row - i][col - i] = 4 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 4 * player;
                        position[row - i][col - i] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row - i;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col - i;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 4 * player;
                    position[row - i][col - i] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[1] = -1;
                        ++length_moves;
                    }
                }
            }

            if (move_permit[2] == 0)
            {
                if (player == 1)
                {
                    if (row - i < 0 || col + i >= 8 || position[row - i][col + i] > 0)
                    {
                        move_permit[2] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (row - i < 0 || col + i >= 8 || position[row - i][col + i] < 0)
                    {
                        move_permit[2] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[2] == 0)
                {
                    previous_figure = position[row - i][col + i];
                    position[row][col] = 0;
                    position[row - i][col + i] = 4 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 4 * player;
                        position[row - i][col + i] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row - i;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col + i;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 4 * player;
                    position[row - i][col + i] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[2] = -1;
                        ++length_moves;
                    }
                }
            }

            if (move_permit[3] == 0)
            {
                if (player == 1)
                {
                    if (row + i >= 8 || col - i < 0 || position[row + i][col - i] > 0)
                    {
                        move_permit[3] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (row + i >= 8 || col - i < 0 || position[row + i][col - i] < 0)
                    {
                        move_permit[3] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[3] == 0)
                {
                    previous_figure = position[row + i][col - i];
                    position[row][col] = 0;
                    position[row + i][col - i] = 4 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 4 * player;
                        position[row + i][col - i] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row + i;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col - i;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 4 * player;
                    position[row + i][col - i] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[3] = -1;
                        ++length_moves;
                    }
                }
            }
        }

        break;



    // Sprawdzenie wszystkich mozliwych ruchow dla krolowej

    case 5:

        for (int i = 1; i < 8; ++i)
        {
            if (length_moves == 8) {break; }

            if (move_permit[0] == 0)
            {
                if (player == 1)
                {
                    if (row + i >= 8 || position[row + i][col] > 0)
                    {
                        move_permit[0] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (row + i >= 8 || position[row + i][col] < 0)
                    {
                        move_permit[0] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[0] == 0)
                {
                    previous_figure = position[row + i][col];
                    position[row][col] = 0;
                    position[row + i][col] = 5 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 5 * player;
                        position[row + i][col] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row + i;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 5 * player;
                    position[row + i][col] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[0] = -1;
                        ++length_moves;
                    }
                }
            }

            if (move_permit[1] == 0)
            {
                if (player == 1)
                {
                    if (row - i < 0 || position[row - i][col] > 0)
                    {
                        move_permit[1] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (row - i < 0 || position[row - i][col] < 0)
                    {
                        move_permit[1] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[1] == 0)
                {
                    previous_figure = position[row - i][col];
                    position[row][col] = 0;
                    position[row - i][col] = 5 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 5 * player;
                        position[row - i][col] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row - i;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 5 * player;
                    position[row - i][col] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[1] = -1;
                        ++length_moves;
                    }
                }
            }

            if (move_permit[2] == 0)
            {
                if (player == 1)
                {
                    if (col + i >= 8 || position[row][col + i] > 0)
                    {
                        move_permit[2] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (col + i >= 8 || position[row][col + i] < 0)
                    {
                        move_permit[2] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[2] == 0)
                {
                    previous_figure = position[row][col + i];
                    position[row][col] = 0;
                    position[row][col + i] = 5 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 5 * player;
                        position[row][col + i] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col + i;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 5 * player;
                    position[row][col + i] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[2] = -1;
                        ++length_moves;
                    }
                }
            }

            if (move_permit[3] == 0)
            {
                if (player == 1)
                {
                    if (col - i < 0 || position[row][col - i] > 0)
                    {
                        move_permit[3] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (col - i < 0 || position[row][col - i] < 0)
                    {
                        move_permit[3] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[3] == 0)
                {
                    previous_figure = position[row][col - i];
                    position[row][col] = 0;
                    position[row][col - i] = 5 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 5 * player;
                        position[row][col - i] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col - i;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 5 * player;
                    position[row][col - i] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[3] = -1;
                        ++length_moves;
                    }
                }
            }

            if (move_permit[4] == 0)
            {
                if (player == 1)
                {
                    if (row + i >= 8 || col + i >= 8 || position[row + i][col + i] > 0)
                    {
                        move_permit[4] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (row + i >= 8 || col + i >= 8 || position[row + i][col + i] < 0)
                    {
                        move_permit[4] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[4] == 0)
                {
                    previous_figure = position[row + i][col + i];
                    position[row][col] = 0;
                    position[row + i][col + i] = 5 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 5 * player;
                        position[row + i][col + i] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row + i;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col + i;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 5 * player;
                    position[row + i][col + i] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[4] = -1;
                        ++length_moves;
                    }
                }
            }

            if (move_permit[5] == 0)
            {
                if (player == 1)
                {
                    if (row - i < 0 || col - i < 0 || position[row - i][col - i] > 0)
                    {
                        move_permit[5] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (row - i < 0 || col - i < 0 || position[row - i][col - i] < 0)
                    {
                        move_permit[5] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[5] == 0)
                {
                    previous_figure = position[row - i][col - i];
                    position[row][col] = 0;
                    position[row - i][col - i] = 5 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 5 * player;
                        position[row - i][col - i] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row - i;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col - i;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 5 * player;
                    position[row - i][col - i] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[5] = -1;
                        ++length_moves;
                    }
                }
            }

            if (move_permit[6] == 0)
            {
                if (player == 1)
                {
                    if (row - i < 0 || col + i >= 8 || position[row - i][col + i] > 0)
                    {
                        move_permit[6] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (row - i < 0 || col + i >= 8 || position[row - i][col + i] < 0)
                    {
                        move_permit[6] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[6] == 0)
                {
                    previous_figure = position[row - i][col + i];
                    position[row][col] = 0;
                    position[row - i][col + i] = 5 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 5 * player;
                        position[row - i][col + i] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row - i;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col + i;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 5 * player;
                    position[row - i][col + i] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[6] = -1;
                        ++length_moves;
                    }
                }
            }

            if (move_permit[7] == 0)
            {
                if (player == 1)
                {
                    if (row + i >= 8 || col - i < 0 || position[row + i][col - i] > 0)
                    {
                        move_permit[7] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (row + i >= 8 || col - i < 0 || position[row + i][col - i] < 0)
                    {
                        move_permit[7] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[7] == 0)
                {
                    previous_figure = position[row + i][col - i];
                    position[row][col] = 0;
                    position[row + i][col - i] = 5 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 5 * player;
                        position[row + i][col - i] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row + i;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col - i;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 5 * player;
                    position[row + i][col - i] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[7] = -1;
                        ++length_moves;
                    }
                }
            }
        }

        break;



    // Sprawdzenie wszystkich mozliwych ruchow dla krola bez mozliwosci roszady

    case 6:

        for (int i = -1; i <= 1; ++i)
        {
            for (int j = -1; j <= 1; ++j)
            {
                if (i == 0 && j == 0) {continue; }

                if (row + i < 8 && row + i >= 0 && col + j < 8 && col + j >= 0)
                {
                    if (position[row + i][col + j] <= 0 && player > 0 || position[row + i][col + j] >= 0 && player < 0)
                    {
                        previous_figure = position[row + i][col + j];
                        position[row][col] = 0;
                        position[row + i][col + j] = 6 * player;

                        if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                        {
                            position[row][col] = 6 * player;
                            position[row + i][col + j] = previous_figure;
                            return -999999;
                        }

                        if (check_king(position, player) == 0)
                        {
                            if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                            else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                            if (first_move == 1)
                            {
                                ptr_actually_moves[*ptr_number_of_moves][2] = row + i;
                                ptr_actually_moves[*ptr_number_of_moves][3] = col + j;
                            }

                            ++*ptr_number_of_moves;
                        }

                        position[row][col] = 6 * player;
                        position[row + i][col + j] = previous_figure;
                    }
                }
            }
        }

        break;



    // Sprawdzenie wszystkich mozliwych ruchow dla krola z mozliwoscia roszady

    case 7:

        for (int i = -1; i <= 1; ++i)
        {
            for (int j = -1; j <= 1; ++j)
            {
                if (i == 0 && j == 0) {continue; }

                if (row + i < 8 && row + i >= 0 && col + j < 8 && col + j >= 0)
                {
                    if (position[row + i][col + j] <= 0 && player > 0 || position[row + i][col + j] >= 0 && player < 0)
                    {
                        previous_figure = position[row + i][col + j];
                        position[row][col] = 0;
                        position[row + i][col + j] = 6 * player;

                        if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                        {
                            position[row][col] = 7 * player;
                            position[row + i][col + j] = previous_figure;
                            return -999999;
                        }

                        if (check_king(position, player) == 0)
                        {
                            if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                            else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                            if (first_move == 1)
                            {
                                ptr_actually_moves[*ptr_number_of_moves][2] = row + i;
                                ptr_actually_moves[*ptr_number_of_moves][3] = col + j;
                            }

                            ++*ptr_number_of_moves;
                        }

                        position[row][col] = 7 * player;
                        position[row + i][col + j] = previous_figure;
                    }
                }
            }
        }

        for (int i = 1; i < 4; ++i)
        {
            if (position[row][col + i] != 0 && position[row][col + i] != 8 * player) {break; }
            if (position[row][col + 1] != 0 || position[row][col + 2] != 0) {break; }

            if (position[row][col + i] == 8 * player)
            {
                if (check_king(position, player) == 1)
                {
                    break;
                }

                position[row][col] = 0;
                position[row][col + 1] = 6 * player;

                if (check_king(position, player) == 1)
                {
                    position[row][col + 1] = 0;
                    position[row][col] = 7 * player;
                    break;
                }

                position[row][col + 1] = 0;
                position[row][col + 2] = 6 * player;

                if (check_king(position, player) == 1)
                {
                    position[row][col + 2] = 0;
                    position[row][col] = 7 * player;
                    break;
                }

                position[row][col + 1] = 2 * player;

                if (check_king(position, player) == 0)
                {
                    if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0); }
                    else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1); }

                    if (first_move == 1)
                    {
                        ptr_actually_moves[*ptr_number_of_moves][2] = row;
                        ptr_actually_moves[*ptr_number_of_moves][3] = col + 2;
                    }

                    ++*ptr_number_of_moves;
                }

                position[row][col + 2] = 0;
                position[row][col + 1] = 0;
                position[row][col] = 7 * player;
                position[row][col + i] = 8 * player;
            }
        }

        for (int i = 0; i < 4; ++i)
        {
            if (position[row][col - i] != 0 && position[row][col - i] != 8 * player) {break; }
            if (position[row][col - 1] != 0 || position[row][col - 2] != 0) {break; }

            if (position[row][col - i] == 8)
            {
                if (check_king(position, player) == 1)
                {
                    break;
                }

                position[row][col] = 0;
                position[row][col - 1] = 6 * player;

                if (check_king(position, player) == 1)
                {
                    position[row][col - 1] = 0;
                    position[row][col] = 7 * player;
                    break;
                }

                position[row][col - 1] = 0;
                position[row][col - 2] = 6 * player;

                if (check_king(position, player) == 1)
                {
                    position[row][col - 2] = 0;
                    position[row][col] = 7 * player;
                    break;
                }

                position[row][col - 1] = 2 * player;

                if (check_king(position, player) == 0)
                {
                    if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0); }
                    else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1); }

                    if (first_move == 1)
                    {
                        ptr_actually_moves[*ptr_number_of_moves][2] = row;
                        ptr_actually_moves[*ptr_number_of_moves][3] = col + 2;
                    }

                    ++*ptr_number_of_moves;
                }

                position[row][col - 2] = 0;
                position[row][col - 1] = 0;
                position[row][col] = 7 * player;
                position[row][col - i] = 8 * player;
            }
        }

        break;



    // Sprawdzenie wszystkich mozliwych ruchow dla wiezy z mozliwoscia roszady

    case 8:

        for (int i = 1; i < 8; ++i)
        {
            if (length_moves == 4) {break; }

            if (move_permit[0] == 0)
            {
                if (player == 1)
                {
                    if (row + i >= 8 || position[row + i][col] > 0)
                    {
                        move_permit[0] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (row + i >= 8 || position[row + i][col] < 0)
                    {
                        move_permit[0] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[0] == 0)
                {
                    previous_figure = position[row + i][col];
                    position[row][col] = 0;
                    position[row + i][col] = 2 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 8 * player;
                        position[row + i][col] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row + i;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 8 * player;
                    position[row + i][col] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[0] = -1;
                        ++length_moves;
                    }
                }
            }

            if (move_permit[1] == 0)
            {
                if (player == 1)
                {
                    if (row - i < 0 || position[row - i][col] > 0)
                    {
                        move_permit[1] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (row - i < 0 || position[row - i][col] < 0)
                    {
                        move_permit[1] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[1] == 0)
                {
                    previous_figure = position[row - i][col];
                    position[row][col] = 0;
                    position[row - i][col] = 2 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 8 * player;
                        position[row - i][col] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row - i;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 8 * player;
                    position[row - i][col] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[1] = -1;
                        ++length_moves;
                    }
                }
            }

            if (move_permit[2] == 0)
            {
                if (player == 1)
                {
                    if (col + i >= 8 || position[row][col + i] > 0)
                    {
                        move_permit[2] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (col + i >= 8 || position[row][col + i] < 0)
                    {
                        move_permit[2] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[2] == 0)
                {
                    previous_figure = position[row][col + i];
                    position[row][col] = 0;
                    position[row][col + i] = 2 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 8 * player;
                        position[row][col + i] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col + i;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 8 * player;
                    position[row][col + i] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[2] = -1;
                        ++length_moves;
                    }
                }
            }

            if (move_permit[3] == 0)
            {
                if (player == 1)
                {
                    if (col - i < 0 || position[row][col - i] > 0)
                    {
                        move_permit[3] = -1;
                        ++length_moves;
                    }
                }
                else
                {
                    if (col - i < 0 || position[row][col - i] < 0)
                    {
                        move_permit[3] = -1;
                        ++length_moves;
                    }
                }

                if (move_permit[3] == 0)
                {
                    previous_figure = position[row][col - i];
                    position[row][col] = 0;
                    position[row][col - i] = 2 * player;

                    if (is_maximizing == 0 && points[- previous_figure * player] > 99999)
                    {
                        position[row][col] = 8 * player;
                        position[row][col - i] = previous_figure;
                        return -999999;
                    }

                    if (check_king(position, player) == 0)
                    {
                        if (is_maximizing == 1) {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth, 0) + points[- previous_figure * player]; }
                        else {ptr_actually_marks[*ptr_number_of_moves] = minmax(position, max_depth - 1, 1) - points[- previous_figure * player]; }

                        if (first_move == 1)
                        {
                            ptr_actually_moves[*ptr_number_of_moves][2] = row;
                            ptr_actually_moves[*ptr_number_of_moves][3] = col - i;
                        }

                        ++*ptr_number_of_moves;
                    }

                    position[row][col] = 8 * player;
                    position[row][col - i] = previous_figure;

                    if (previous_figure != 0)
                    {
                        move_permit[3] = -1;
                        ++length_moves;
                    }
                }
            }
        }

        break;



    default:

        break;
    }



    // W zaleznosci od maksymalizowania czy minimalizowania funkcji
    // szukamy najlepszego ruchu w tej iteracji

    if (is_maximizing == 1)
    {
        for (size_t i = 0; i < *ptr_number_of_moves; ++i)
        {
            if (ptr_actually_marks[i] > actually_mark)
            {
                actually_mark = ptr_actually_marks[i];
                actually_move[0] = ptr_actually_moves[i][2];
                actually_move[1] = ptr_actually_moves[i][3];
                actually_new_figure = ptr_actually_figures[i];
            }
        }
    }
    else
    {
        for (size_t i = 0; i < *ptr_number_of_moves; ++i)
        {
            if (ptr_actually_marks[i] < actually_mark)
            {
                actually_mark = ptr_actually_marks[i];
                actually_move[0] = ptr_actually_moves[i][2];
                actually_move[1] = ptr_actually_moves[i][3];
                actually_new_figure = ptr_actually_figures[i];
            }
        }
    }



    // Po znalezieniu najlepszego ruchu w tej iteracji zwracamy
    // uzyskany wynik do zmiennych

    ptr_actually_move[0] = actually_move[0];
    ptr_actually_move[1] = actually_move[1];
    *ptr_actually_new_figure = actually_new_figure;

    return actually_mark;
}



// Funkcja zaczynajaca algorytm zwracajaca najlepszy ruch dla gracza

int best_move(int** position, int max_depth, int moves[200][4], long int marks[200], int figures[200], int* number_moves)
{
    long int best_mark = -9999999;
    int best_move[4] = {-1, -1, -1, -1};
    int best_new_figure = 0;

    for (int row = 0; row < 8; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            if (position[row][col] > 0)
            {
                int actually_mark = 0;
                int actually_move[2] = {-1, -1};
                int actually_new_figure = 0;

                int actually_moves[50][4];
                long int actually_marks[50];
                int actually_figures[50];
                int actually_number_moves = 0;

                actually_mark = figure_moves(position, 1, row, col, max_depth, 1, 1, actually_move, &actually_new_figure, &actually_number_moves, actually_marks, actually_moves, actually_figures);

                for (size_t i = 0; i < actually_number_moves; ++i)
                {
                    moves[*number_moves + i][0] = row;
                    moves[*number_moves + i][1] = col;
                    moves[*number_moves + i][2] = actually_moves[i][2];
                    moves[*number_moves + i][3] = actually_moves[i][3];

                    marks[*number_moves + i] = actually_marks[i];

                    figures[*number_moves + i] = actually_figures[i];
                }

                *number_moves += actually_number_moves;

                if (actually_number_moves > 0 && actually_mark > best_mark)
                {
                    best_mark = actually_mark;
                    best_move[0] = row;
                    best_move[1] = col;
                    best_move[2] = actually_move[0];
                    best_move[3] = actually_move[1];
                    best_new_figure = actually_new_figure;
                }
            }
        }
    }



    /*
    if (best_move[0] >= 0 && best_move[1] >= 0 && best_move[2] >= 0 && best_move[3] >= 0)
    {
        if (best_move[0] < 8 && best_move[1] < 8 && best_move[2] < 8 && best_move[3] < 8)
        {
            if (best_move[2] == 0 && position[best_move[0]][best_move[1]] == 1)
            {
                position[best_move[2]][best_move[3]] = best_new_figure;
                position[best_move[0]][best_move[1]] = 0;
            }
            else
            {
                if (position[best_move[0]][best_move[1]] == 7) {position[best_move[0]][best_move[1]] = 6; }
                if (position[best_move[0]][best_move[1]] == 8) {position[best_move[0]][best_move[1]] = 2; }

                position[best_move[2]][best_move[3]] = position[best_move[0]][best_move[1]];
                position[best_move[0]][best_move[1]] = 0;
            }
        }
    }
    */



    /*
    printf("(%d)", best_move[0]);
    printf("(%d)", best_move[1]);
    printf("(%d)", best_move[2]);
    printf("(%d)", best_move[3]);
    printf("|%d|\t", *number_moves);
    */



    return best_mark;
}



// Funkcja minmax dzialajaca kooperatywnie z funkcja figures_moves za pomoca
// rekurencji ocenia jakosc danego ruchu

int minmax(int** position, int max_depth, int is_maximizing)
{
    if (max_depth == 0)
    {
        return 0;
    }

    if (is_maximizing)
    {
        long int best_mark = -9999999;

        for (size_t row = 0; row < 8; ++row)
        {
            for (size_t col = 0; col < 8; ++col)
            {
                if (position[row][col] > 0)
                {
                    int actually_mark = 0;
                    int actually_move[2] = {-1, -1};
                    int actually_new_figure = 0;

                    int actually_moves[50][4];
                    long int actually_marks[50];
                    int actually_figures[50];
                    int actually_number_moves = 0;

                    actually_mark = figure_moves(position, 1, row, col, max_depth, 1, 0, actually_move, &actually_new_figure, &actually_number_moves, actually_marks, actually_moves, actually_figures);

                    if (actually_mark > best_mark)
                    {
                        best_mark = actually_mark;
                    }
                }
            }
        }

        return best_mark;
    }
    else
    {
        long int worst_mark = 9999999;

        for (size_t row = 0; row < 8; ++row)
        {
            for (size_t col = 0; col < 8; ++col)
            {
                if (position[row][col] < 0)
                {
                    int actually_mark = 0;
                    int actually_move[2] = {-1, -1};
                    int actually_new_figure = 0;

                    int actually_moves[50][4];
                    long int actually_marks[50];
                    int actually_figures[50];
                    int actually_number_moves = 0;

                    actually_mark = figure_moves(position, -1, row, col, max_depth, 0, 0, actually_move, &actually_new_figure, &actually_number_moves, actually_marks, actually_moves, actually_figures);

                    if (actually_mark < worst_mark)
                    {
                        worst_mark = actually_mark;
                    }
                }
            }
        }

        return worst_mark;
    }
}



// Funkcja sprawdzajaca czy krol danego gracza znajduje sie na polu bicia

int check_king(int** position, int player)
{
    int king = 6 * player;
    int checks[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    int checks_status = 0;

    int row;
    int col;



    for (int i = 0; i < 8; ++i)
    {
        for (int j = 0; j < 8; ++j)
        {
            if (position[i][j] == king || position[i][j] == king + player)
            {
                row = i;
                col = j;
                break;
            }
        }
    }



    for (int i = 1; i < 8; ++i)
    {
        if (checks_status == 8) {break; }

        if (checks[0] == 0)
        {
            if (row + i >= 8 || position[row + i][col] != 0 && position[row + i][col] != (-player) * 5 && position[row + i][col] != (-player) * 2 && position[row + i][col] != (-player) * 6 && position[row + i][col] != (-player) * 7 && position[row + i][col] != (-player) * 8)
            {
                checks[0] = -1;
                ++checks_status;
            }

            if (checks[0] == 0)
            {
                if (i == 1 && (position[row + i][col] == (-player) * 6 || position[row + i][col] == (-player) * 7))
                {
                    return 1;
                }
                else if (i != 1 && (position[row + i][col] == (-player) * 6 || position[row + i][col] == (-player) * 7))
                {
                    checks[0] = -1;
                    ++checks_status;
                }
            }

            if (checks[0] == 0 && position[row + i][col] != 0 && (position[row + i][col] == (-player) * 5 || position[row + i][col] == (-player) * 2 || position[row + i][col] == (-player) * 8))
            {
                return 1;
            }
        }

        if (checks[1] == 0)
        {
            if (row - i < 0 || position[row - i][col] != 0 && position[row - i][col] != (-player) * 5 && position[row - i][col] != (-player) * 2 && position[row - i][col] != (-player) * 6 && position[row - i][col] != (-player) * 7 && position[row - i][col] != (-player) * 8)
            {
                checks[1] = -1;
                ++checks_status;
            }

            if (checks[1] == 0)
            {
                if (i == 1 && (position[row - i][col] == (-player) * 6 || position[row - i][col] == (-player) * 7))
                {
                    return 1;
                }
                else if (i != 1 && (position[row - i][col] == (-player) * 6 || position[row - i][col] == (-player) * 7))
                {
                    checks[1] = -1;
                    ++checks_status;
                }
            }

            if (checks[1] == 0 && position[row - i][col] != 0 && (position[row - i][col] == (-player) * 5 || position[row - i][col] == (-player) * 2 || position[row - i][col] == (-player) * 8))
            {
                return 1;
            }
        }

        if (checks[2] == 0)
        {
            if (col + i >= 8 || position[row][col + i] != 0 && position[row][col + i] != (-player) * 5 && position[row][col + i] != (-player) * 2 && position[row][col + i] != (-player) * 6 && position[row][col + i] != (-player) * 7 && position[row][col + i] != (-player) * 8)
            {
                checks[2] = -1;
                ++checks_status;
            }

            if (checks[2] == 0)
            {
                if (i == 1 && (position[row][col + i] == (-player) * 6 || position[row][col + i] == (-player) * 7))
                {
                    return 1;
                }
                else if (i != 1 && (position[row][col + i] == (-player) * 6 || position[row][col + i] == (-player) * 7))
                {
                    checks[2] = -1;
                    ++checks_status;
                }
            }

            if (checks[2] == 0 && position[row][col + i] != 0 && (position[row][col + i] == (-player) * 5 || position[row][col + i] == (-player) * 2 || position[row][col + i] == (-player) * 8))
            {
                return 1;
            }
        }

        if (checks[3] == 0)
        {
            if (col - i < 0 || position[row][col - i] != 0 && position[row][col - i] != (-player) * 5 && position[row][col - i] != (-player) * 2 && position[row][col - i] != (-player) * 6 && position[row][col - i] != (-player) * 7 && position[row][col - i] != (-player) * 8)
            {
                checks[3] = -1;
                ++checks_status;
            }

            if (checks[3] == 0)
            {
                if (i == 1 && (position[row][col - i] == (-player) * 6 || position[row][col - i] == (-player) * 7))
                {
                    return 1;
                }
                else if (i != 1 && (position[row][col - i] == (-player) * 6 || position[row][col - i] == (-player) * 7))
                {
                    checks[3] = -1;
                    ++checks_status;
                }
            }

            if (checks[3] == 0 && position[row][col - i] != 0 && (position[row][col - i] == (-player) * 5 || position[row][col - i] == (-player) * 2 || position[row][col - i] == (-player) * 8))
            {
                return 1;
            }
        }

        if (checks[4] == 0)
        {
            if (row + i >= 8 || col + i >= 8 || position[row + i][col + i] != 0 && position[row + i][col + i] != (-player) * 5 && position[row + i][col + i] != (-player) * 4 && position[row + i][col + i] != (-player) * 1 && position[row + i][col + i] != (-player) * 6 && position[row + i][col + i] != (-player) * 7)
            {
                checks[4] = -1;
                ++checks_status;
            }

            if (checks[4] == 0)
            {
                if (row + i == row - player && position[row + i][col + i] == (-player) * 1)
                {
                    return 1;
                }

                if (row + i != row - player && position[row + i][col + i] == (-player) * 1)
                {
                    checks[4] = -1;
                    ++checks_status;
                }
            }

            if (checks[4] == 0)
            {
                if (i == 1 && (position[row + i][col + i] == (-player) * 6 || position[row + i][col + i] == (-player) * 7))
                {
                    return 1;
                }
                else if (i != 1 && (position[row + i][col + i] == (-player) * 6 || position[row + i][col + i] == (-player) * 7))
                {
                    checks[4] = -1;
                    ++checks_status;
                }
            }

            if (checks[4] == 0 && position[row + i][col + i] != 0 && (position[row + i][col + i] == (-player) * 5 || position[row + i][col + i] == (-player) * 4))
            {
                return 1;
            }
        }

        if (checks[5] == 0)
        {
            if (row + i >= 8 || col - i < 0 || position[row + i][col - i] != 0 && position[row + i][col - i] != (-player) * 5 && position[row + i][col - i] != (-player) * 4 && position[row + i][col - i] != (-player) * 1 && position[row + i][col - i] != (-player) * 6 && position[row + i][col - i] != (-player) * 7)
            {
                checks[5] = -1;
                ++checks_status;
            }

            if (checks[5] == 0)
            {
                if (row + i == row - player && position[row + i][col - i] == (-player) * 1)
                {
                    return 1;
                }

                if (row + i != row - player && position[row + i][col - i] == (-player) * 1)
                {
                    checks[5] = -1;
                    ++checks_status;
                }
            }

            if (checks[5] == 0)
            {
                if (i == 1 && (position[row + i][col - i] == (-player) * 6 || position[row + i][col - i] == (-player) * 7))
                {
                    return 1;
                }
                else if (i != 1 && (position[row + i][col - i] == (-player) * 6 || position[row + i][col - i] == (-player) * 7))
                {
                    checks[5] = -1;
                    ++checks_status;
                }
            }

            if (checks[5] == 0 && position[row + i][col - i] != 0 && (position[row + i][col - i] == (-player) * 5 || position[row + i][col - i] == (-player) * 4))
            {
                return 1;
            }
        }

        if (checks[6] == 0)
        {
            if (row - i < 0 || col - i < 0 || position[row - i][col - i] != 0 && position[row - i][col - i] != (-player) * 5 && position[row - i][col - i] != (-player) * 4 && position[row - i][col - i] != (-player) * 1 && position[row - i][col - i] != (-player) * 6 && position[row - i][col - i] != (-player) * 7)
            {
                checks[6] = -1;
                ++checks_status;
            }

            if (checks[6] == 0)
            {
                if (row - i == row - player && position[row - i][col - i] == (-player) * 1)
                {
                    return 1;
                }

                if (row - i != row - player && position[row - i][col - i] == (-player) * 1)
                {
                    checks[6] = -1;
                    ++checks_status;
                }
            }

            if (checks[6] == 0)
            {
                if (i == 1 && (position[row - i][col - i] == (-player) * 6 || position[row - i][col - i] == (-player) * 7))
                {
                    return 1;
                }
                else if (i != 1 && (position[row - i][col - i] == (-player) * 6 || position[row - i][col - i] == (-player) * 7))
                {
                    checks[6] = -1;
                    ++checks_status;
                }
            }

            if (checks[6] == 0 && position[row - i][col - i] != 0 && (position[row - i][col - i] == (-player) * 5 || position[row - i][col - i] == (-player) * 4))
            {
                return 1;
            }
        }

        if (checks[7] == 0)
        {
            if (row - i < 0 || col + i >= 8 || position[row - i][col + i] != 0 && position[row - i][col + i] != (-player) * 5 && position[row - i][col + i] != (-player) * 4 && position[row - i][col + i] != (-player) * 1 && position[row - i][col + i] != (-player) * 6 && position[row - i][col + i] != (-player) * 7)
            {
                checks[7] = -1;
                ++checks_status;
            }

            if (checks[7] == 0)
            {
                if (row - i == row - player && position[row - i][col + i] == (-player) * 1)
                {
                    return 1;
                }

                if (row - i != row - player && position[row - i][col + i] == (-player) * 1)
                {
                    checks[7] = -1;
                    ++checks_status;
                }
            }

            if (checks[7] == 0)
            {
                if (i == 1 && (position[row - i][col + i] == (-player) * 6 || position[row - i][col + i] == (-player) * 7))
                {
                    return 1;
                }
                else if (i != 1 && (position[row - i][col + i] == (-player) * 6 || position[row - i][col + i] == (-player) * 7))
                {
                    checks[7] = -1;
                    ++checks_status;
                }
            }

            if (checks[7] == 0 && position[row - i][col + i] != 0 && (position[row - i][col + i] == (-player) * 5 || position[row - i][col + i] == (-player) * 4))
            {
                return 1;
            }
        }
    }



    for (int k = -1; k <= 1; k = k + 2)
    {
        for (int l = -1; l <= 1; l = l + 2)
        {
            if (row + 1*k < 8 && row + 1*k >= 0 && col + 2*l < 8 && col + 2*l >= 0)
            {
                if (position[row + 1*k][col + 2*l] == (-player) * 3)
                {
                    return 1;
                }
            }

            if (row + 2*k < 8 && row + 2*k >= 0 && col + 1*l < 8 && col + 1*l >= 0)
            {
                if (position[row + 2*k][col + 1*l] == (-player) * 3)
                {
                    return 1;
                }
            }
        }
    }



    return 0;
}
