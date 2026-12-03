/*
    Name: Aarish Ifham
    Roll No: 26K-2509
    Section: BDS-1A

    Question 4: Pentagon Pattern

    Description:
    This program prints a pentagon pattern using '*' for an odd value of N.
    The pattern is first stored in a 2D character array (pattern) and then
    displayed on the screen.
*/

#include <stdio.h>
#define MAXR 130
#define MAXC 260

int main()
{
    char pattern[MAXR][MAXC];
    int size;
    int totalRows, totalCols, center;
    int row, col;
    int step;

    printf("Enter an odd value of N (3 to 61): ");

    /* Checks if the input is a valid integer */
    if (scanf("%d", &size) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    /* Validates the range and parity(odd or even) of N */
    if (size < 3 || size > 61 || size % 2 == 0)
    {
        printf("Invalid input. N must be odd and between 3 and 61.\n");
        return 1;
    }

    /* Calculates the dimensions of the pattern */
    totalRows = 2 * size - 1;
    totalCols = 4 * size - 3;
    center = 2 * size - 2;

    for (row = 0; row < totalRows; row++)
    {
        for (col = 0; col < totalCols; col++)
        {
            pattern[row][col] = ' ';
        }
    }

    /* Draws the two upper sides of the pentagon */
    for (row = 0; row <= size - 1; row++)
    {
        pattern[row][center - (2 * row)] = '*';
        pattern[row][center + (2 * row)] = '*';
    }

    /* Draws the two lower slant sides */
    for (step = 1; step <= size - 2; step++)
    {
        pattern[size - 1 + step][step] = '*';
        pattern[size - 1 + step][totalCols - 1 - step] = '*';
    }

    /* Draws the bottom side of the pentagon */
    for (col = size - 1; col <= 3 * size - 3; col = col + 2)
    {
        pattern[totalRows - 1][col] = '*';
    }

    /* Prints the completed pentagon pattern */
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

