
#include <stdio.h>

char board[3][3];

void displayBoard()
{
    int i, j;

    printf("\n");

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            printf(" %c ", board[i][j]);

            if (j < 2)
                printf("|");
        }

        printf("\n");

        if (i < 2)
            printf("---|---|---\n");
    }
}


int checkWinner()
{
    int i;

   
    for (i = 0; i < 3; i++)
    {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
            return 1;

        if (board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
            return 1;
    }

   
    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
        return 1;

    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
        return 1;

    return 0;
}
int main()
{
    int i, j, row, col, player = 1, moves = 0;
    char mark;

   
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            board[i][j] = ' ';

    printf("TIC TAC TOE GAME\n");

    while (moves < 9)
    {
        displayBoard();

        mark = (player == 1) ? 'X' : 'O';

        printf("\nPlayer %d (%c), enter row and column (1-3): ",
               player, mark);

        scanf("%d %d", &row, &col);

        row--;
        col--;

     
        if (row < 0 || row >= 3 || col < 0 || col >= 3 ||
            board[row][col] != ' ')
        {
            printf("Invalid move! Try again.\n");
            continue;
        }

        board[row][col] = mark;
        moves++;

    
        if (checkWinner())
        {
            displayBoard();
            printf("\nPlayer %d (%c) wins!\n", player, mark);
            return 0;
        }
        player = (player == 1) ? 2 : 1;
    }

    displayBoard();
    printf("\nGame Draw!\n");

    return 0;
}

