/*
    Name: Aarish Ifham
    Roll No: 26K-2509
    Section: BDS-1A

    Question 5: Star (Pentagram-like) Pattern

    Description:
    This program prints a star pattern for an odd value of N.
    The pattern is first stored in a 2D character array and
    then displayed on the screen.
*/
#include <stdio.h>
#define MAXR 200
#define MAXC 260

int main()
{
    char pattern[MAXR][MAXC];
    int size;
    int totalRows, totalCols;
    int center;
    int row, col;
    int offset;
  
    printf("Enter an odd value of N (3 to 61): ");
    if (scanf("%d", &size) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }
    if (size < 3 || size > 61 || size % 2 == 0)
    {
        printf("Invalid input. N must be odd and between 3 and 61.\n");
        return 1;
    }
    totalRows = 3 * size - 2;
    totalCols = 4 * size - 3;
    center = 2 * size - 2;

    /* Fills the pattern with spaces */
    for (row = 0; row < totalRows; row++)
    {
        for (col = 0; col < totalCols; col++)
        {
            pattern[row][col] = ' ';
        }
    }

    /* Draws the two upper sides */
    for (row = 0; row <= size - 1; row++)
    {
        pattern[row][center - row] = '*';
        pattern[row][center + row] = '*';
    }

    /* Draws the horizontal arms */
    for (col = 0; col < size; col++)
    {
        pattern[size - 1][col] = '*';
        pattern[size - 1][totalCols - 1 - col] = '*';
    }

    /* Draws the downward inward lines */
    for (row = size - 1; row <= 3 * size - 4; row++)
    {
        offset = row - (size - 1);

        pattern[row][offset] = '*';
        pattern[row][totalCols - 1 - offset] = '*';
    }

    /* Draw the lower legs */
    for (row = 2 * size - 2; row <= 3 * size - 3; row++)
    {
        offset = 3 * size - 3 - row;

        pattern[row][offset] = '*';
        pattern[row][totalCols - 1 - offset] = '*';
    }

    /* Prints the pattern */
    printf("\n");
    for (row = 0; row < totalRows; row++)
    {
        for (col = 0; col < totalCols; col++)
        {
            printf("%c", pattern[row][col]);
        }
        printf("\n");
    }
    return 0;
}

