/*
 * Sudoku Solver
 * 
 * Peter Houwen, December 2025
 * 
 */

 #include <stdio.h>

 /* Prototype functions */
int possible(int r, int c, int d);
void read();
void solve();
void show();

/* Global variables */
int sudoku[81]; /* Array*/

#define FILENAME "data/sudoku"

 /*
  * Main
  */
 int main(int argc, char **argv)
 {
    extern int sudoku[];
    printf("Sudoku solver!\n");
    read();
    show();
    printf("\nResult:\n");
    solve();
    return 0;
}

void read()
{
    extern int sudoku[];
    int i = 0; /* counter */

    FILE *fp;
    fp = fopen(FILENAME, "r");
    int c;
    while ((c = getc(fp)) != EOF)
    {
        if (c >= 48 && c <= 57) /* Only digits 0-9 are needed */
            sudoku[i++] = c - 48; /* Convert to digits 0-9 */
    }
    fclose(fp);
}


int possible(int r, int c, int d)
{
    extern int sudoku[];
    int i, j;

    /* Row */
    for (int j = 0; j < 9; j++)
    {
        i = r * 9 + j;
        if (sudoku[i] == d)
            return 0;
    }

    /* Column */
    for (int j = 0; j < 9; j++)
    {
        i = c + j * 9;
        if (sudoku[i] == d)
            return 0;
    }

    /* Segment */
    int x, y, index;

    x = c / 3 * 3;
    y = r / 3 * 3;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
        {
            index = (i + y) * 9 + (j + x);
            if (sudoku[index] == d)
                return 0;
        }

    return 1;
}


void solve()
{
    extern int sudoku[];
    int r, c, i;
    // int myNum;
    for (r = 0; r < 9; r++)
        for (c = 0; c < 9; c++)
        {
            i = r * 9 + c;
            if (sudoku[i] == 0)
            {
                for (int d = 1; d < 10; d++)
                {
                    if (possible(r, c, d))
                    {
                        sudoku[i] = d;
                        solve();
                        sudoku[i] = 0;
                    }
                }
                return;
            }               
        }
    show();
    // scanf("%d", &myNum);
}

void show()
{
    extern int sudoku[];
    int i, j, d;
    for (j = 0; j < 9; j++)
    {
        for (i = 0; i < 9; i++)
        {
            d = sudoku[j * 9 + i];
            if (d == 0)
                printf(". ");
            else
                printf("%d ", d);
        }
        printf("\n");
    }
}