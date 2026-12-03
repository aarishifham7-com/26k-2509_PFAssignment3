/*
    Name: Aarish Ifham
    Roll No: 26K-2509
    Section: BDS-1A

    Question 1: Conway's Game of Life

    Description:
    This program simulates Conway's Game of Life using dynamically
    allocated 2D arrays. The initial grid and the number of generations
    are read from an input file provided through the command line.
    The program applies the Game of Life rules and displays the grid
    after every generation.
*/

#include <stdio.h>
#include <stdlib.h>

void showGeneration(int **grid, int size, int generation)
{
    int row, col;
    printf("Generation %d:\n", generation);
    for (row = 0; row < size; row++)
    {
        for (col = 0; col < size; col++)
        {
            if (grid[row][col] == 1)
                printf("# ");
            else
                printf(". ");
        }
        printf("\n");
    }
    printf("\n");
}

void releaseGrid(int **grid, int size)
{
    int row;
    if (grid == NULL)
        return;
    for (row = 0; row < size; row++)
        free(grid[row]);
    free(grid);
}

/* Creates a size × size grid and initializes all cells with 0 */
int **makeGrid(int size)
{
    int **grid;
    int row, col;
    grid = (int **)malloc(size * sizeof(int *));
    if (grid == NULL)
        return NULL;
    for (row = 0; row < size; row++)
    {
        grid[row] = (int *)calloc(size, sizeof(int));

        /* Free previously allocated memory if allocation fails */
        if (grid[row] == NULL)
        {
            for (col = 0; col < row; col++)
                free(grid[col]);
            free(grid);
            return NULL;
        }
    }
    return grid;
}

/* Counts the number of live neighbours around a cell */
int getLiveNeighbors(int **grid, int size, int row, int col)
{
    int count = 0;
    int dr, dc;
    int nr, nc;
    for (dr = -1; dr <= 1; dr++)
    {
        for (dc = -1; dc <= 1; dc++)
          {
            if (dr == 0 && dc == 0)
                continue;
            nr = row + dr;
            nc = col + dc;
            if (nr >= 0 && nr < size && nc >= 0 && nc < size)
                count += grid[nr][nc];
        }
    }
    return count;
}

int main(int argc, char *argv[])
{
    FILE *inputFile;
    int size;
    int generationCount;
    int generation;
    int row, col;
    int liveNeighbors;
    int **currentGrid;
    int **nextGrid;
    int **swapGrid;
    if (argc != 2)
    {
        printf("Usage: %s input.txt\n", argv[0]);
        return 1;
    }
    /* Open the input file */
    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL)
    {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }
    /* Read the grid size and number of generations */
    if (fscanf(inputFile, "%d", &size) != 1 ||
        fscanf(inputFile, "%d", &generationCount) != 1 ||
        size <= 0 || generationCount < 0)
    {
        printf("Error: Invalid input.\n");
        fclose(inputFile);
        return 1;
    }
    /* Allocate memory for the current and next grids */
    currentGrid = makeGrid(size);
    nextGrid = makeGrid(size);
    if (currentGrid == NULL || nextGrid == NULL)
    {
        printf("Error: Memory allocation failed.\n");
        releaseGrid(currentGrid, size);
        releaseGrid(nextGrid, size);
        fclose(inputFile);
        return 1;
    }
    /* Read the initial grid values from the file */
    for (row = 0; row < size; row++)
    {
        for (col = 0; col < size; col++)
        {
            if (fscanf(inputFile, "%d", &currentGrid[row][col]) != 1)
            {
                printf("Error: Missing grid values.\n");
                releaseGrid(currentGrid, size);
                releaseGrid(nextGrid, size);
                fclose(inputFile);
                return 1;
            }
        }
    }
    fclose(inputFile);

    /* Display the initial generation */
    showGeneration(currentGrid, size, 0);
  
    for (generation = 1; generation <= generationCount; generation++)
    {
        for (row = 0; row < size; row++)
        {
            for (col = 0; col < size; col++)
            {
                /* Count the neighbours of the current cell */
                liveNeighbors = getLiveNeighbors(currentGrid, size, row, col);
                /* Apply Conway's Game of Life rules */
                if (currentGrid[row][col] == 1)
                {
                    if (liveNeighbors == 2 || liveNeighbors == 3)
                        nextGrid[row][col] = 1;
                    else
                        nextGrid[row][col] = 0;
                }
                else
                {
                    if (liveNeighbors == 3)
                        nextGrid[row][col] = 1;
                    else
                        nextGrid[row][col] = 0;
                }
            }
        }

        /* Swapping of the current and next grids */
        swapGrid = currentGrid;
        currentGrid = nextGrid;
        nextGrid = swapGrid;

        /* Display the new generation */
        showGeneration(currentGrid, size, generation);
    }

    /* Frees all dynamically allocated memory */
    releaseGrid(currentGrid, size);
    releaseGrid(nextGrid, size);
    return 0;
}

