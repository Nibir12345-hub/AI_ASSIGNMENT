
#include <stdio.h>
#include <stdlib.h>

#define N 3

int goal[3][3] = {
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 0}
};

int calculateH(int a[3][3])
{
    int i, j, h = 0;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            if (a[i][j] != 0)
            {
                int value = a[i][j] - 1;
                int x = value / 3;
                int y = value % 3;

                h += abs(i - x) + abs(j - y);
            }
        }
    }

    return h;
}

void display(int a[3][3])
{
    int i, j;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            if (a[i][j] == 0)
                printf("   ");
            else
                printf(" %d ", a[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    int a[3][3];
    int i, j, x = 0, y = 0;
    int newX, newY, temp;
    int moves = 0;

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    printf("Enter the initial 8 puzzle (use 0 for blank):\n");

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            scanf("%d", &a[i][j]);

            if (a[i][j] == 0)
            {
                x = i;
                y = j;
            }
        }
    }

    printf("\nInitial State:\n");
    display(a);

    while (calculateH(a) != 0 && moves < 100)
    {
        int bestH = 1000;
        int bestX = -1, bestY = -1;

        for (i = 0; i < 4; i++)
        {
            newX = x + dx[i];
            newY = y + dy[i];

            if (newX >= 0 && newX < 3 &&
                newY >= 0 && newY < 3)
            {
                temp = a[x][y];
                a[x][y] = a[newX][newY];
                a[newX][newY] = temp;

                int h = calculateH(a);

                if (h < bestH)
                {
                    bestH = h;
                    bestX = newX;
                    bestY = newY;
                }

               
                temp = a[x][y];
                a[x][y] = a[newX][newY];
                a[newX][newY] = temp;
            }
        }

        if (bestX == -1 || bestH >= calculateH(a))
        {
            printf("\nSolution not found by this search.\n");
            return 0;
        }

       
        temp = a[x][y];
        a[x][y] = a[bestX][bestY];
        a[bestX][bestY] = temp;

        x = bestX;
        y = bestY;
        moves++;

        printf("\nMove %d:\n", moves);
        display(a);
    }

    if (calculateH(a) == 0)
        printf("\nPuzzle Solved Successfully!\n");

    return 0;
}

