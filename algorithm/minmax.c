// TODO ALL BARTOSZ MLYNARSKI - opis w minmax_call



#include <stdio.h>
#include <stdlib.h>



int minmax(int** position, int max_depth)
{
    int mark = 0;


    return mark;
}



int main(int argc, char *argv[])
{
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



    // Wywolanie funkcji z algorytmem minmax()

    int mark = 0;
    mark = minmax(board, max_depth);



    // Zwrocenie wynikow dzialania funkcji za pomoca funkcji printf()

    printf("%d\n", mark);

    for (size_t i = 0; i < 8; ++i)
    {
        for (size_t j = 0; j < 8; ++j)
        {
            printf(" %d", board[i][j]);
        }
        printf("\n");
    }



    // Zwolnienie zaalokowanej pamieci

    for (size_t i = 0; i < 8; ++i)
    {
        free(board[i]);
    }

    free(board);



    return 0;
}
