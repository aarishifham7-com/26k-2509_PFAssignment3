/*
    Name: Aarish Ifham
    Roll No: 26K-2509
    Section: BDS-1A

    Question 2: 3D FFT Using 2D/1D FFT

    Description:
    This program performs a 3D Fast Fourier Transform (FFT) on data
    stored in a file. It first applies a 2D FFT on every sheet of the
    3D volume, then transposes the volume, and finally applies a 1D FFT
    along the remaining dimension. The magnitude of the frequency
    spectrum is displayed for the first slice.
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI 3.14159265

/* Allocates memory for a 3D volume */
float ***makeVolume(int size, float **block)
{
    int rowIndex, colIndex;
    float ***arr;
    *block = (float *)calloc(size * size * size, sizeof(float));
    if (*block == NULL)
        return NULL;
    arr = (float ***)malloc(size * sizeof(float **));
    if (arr == NULL)
    {
        free(*block);
        return NULL;
    }
    for (rowIndex = 0; rowIndex < size; rowIndex++)
    {
        arr[rowIndex] = (float **)malloc(size * sizeof(float *));

        if (arr[rowIndex] == NULL)
        {
            for (colIndex = 0; colIndex < rowIndex; colIndex++)
            {
                free(arr[colIndex]);
            }
            free(arr);
            free(*block);
            return NULL;
        }
      
        for (colIndex = 0; colIndex < size; colIndex++)
        {
            arr[rowIndex][colIndex] = &(*block)[rowIndex * size * size + colIndex * size];
        }
    }
    return arr;
}

/* Frees the allocated 3D volume */
void releaseVolume(float ***arr, float *block, int size)
{
    int rowIndex;
    if (arr == NULL)
        return;
    for (rowIndex = 0; rowIndex < size; rowIndex++)
    {
        free(arr[rowIndex]);
    }
    free(arr);
    free(block);
}

void transform1D(float *realPart, float *imagPart, int size)
{
    int rowIndex, colIndex, step;
    int stageLength, bitMask;
    float temp;
  
    colIndex = 0;
    for (rowIndex = 1; rowIndex < size; rowIndex++)
    {
        bitMask = size / 2;
        while (colIndex & bitMask)
        {
            colIndex = colIndex ^ bitMask;
            bitMask = bitMask / 2;
        }
        colIndex = colIndex ^ bitMask;
        if (rowIndex < colIndex)
        {
            temp = realPart[rowIndex];
            realPart[rowIndex] = realPart[colIndex];
            realPart[colIndex] = temp;
            temp = imagPart[rowIndex];
            imagPart[rowIndex] = imagPart[colIndex];
            imagPart[colIndex] = temp;
        }
    }
  
    for (stageLength = 2; stageLength <= size; stageLength = stageLength * 2)
    {
        float angle = -2 * PI / stageLength;
        for (rowIndex = 0; rowIndex < size; rowIndex = rowIndex + stageLength)
        {
            for (step = 0; step < stageLength / 2; step++)
            {
                float wr = cos(angle * step);
                float wi = sin(angle * step);
                int a = rowIndex + step;
                int b = rowIndex + step + stageLength / 2;
                float vr = realPart[b] * wr - imagPart[b] * wi;
                float vi = realPart[b] * wi + imagPart[b] * wr;
                realPart[b] = realPart[a] - vr;
                imagPart[b] = imagPart[a] - vi;
                realPart[a] = realPart[a] + vr;
                imagPart[a] = imagPart[a] + vi;
            }
        }
    }
}

void transform2D(float **realPart, float **imagPart, int size)
{
    int rowIndex, colIndex;
    float *columnReal;
    float *columnImag;
    columnReal = (float *)malloc(size * sizeof(float));
    columnImag = (float *)malloc(size * sizeof(float));
  
    /* Checks memory allocation */
    if (columnReal == NULL || columnImag == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }
  
    for (rowIndex = 0; rowIndex < size; rowIndex++)
    {
        transform1D(realPart[rowIndex], imagPart[rowIndex], size);
    }

    /* Apply 1D FFT on every column */
    for (colIndex = 0; colIndex < size; colIndex++)
    {
        for (rowIndex = 0; rowIndex < size; rowIndex++)
        {
            columnReal[rowIndex] = realPart[rowIndex][colIndex];
            columnImag[rowIndex] = imagPart[rowIndex][colIndex];
        }
        transform1D(columnReal, columnImag, size);
        for (rowIndex = 0; rowIndex < size; rowIndex++)
        {
            realPart[rowIndex][colIndex] = columnReal[rowIndex];
            imagPart[rowIndex][colIndex] = columnImag[rowIndex];
        }
    }
    free(columnReal);
    free(columnImag);
}

int main()
{
    int size;
    int slice, row, col;
    FILE *inputFile;
    float *realBlock;
    float *imagBlock;
    float *transposedRealBlock;
    float *transposedImagBlock;
    float ***realPart;
    float ***imagPart;
    float ***transposedReal;
    float ***transposedImag;
  
    /* Opens the input file */
    inputFile = fopen("grid3d.txt", "r");
    if (inputFile == NULL)
    {
        printf("Error: File not found\n");
        return 1;
    }
  
    fscanf(inputFile, "%d", &size);
  
    if (size <= 0 || (size & (size - 1)) != 0)
    {
        printf("Error: size must be power of 2\n");
        fclose(inputFile);
        return 1;
    }

    /* Allocate memory for real and imaginary volumes */
    realPart = makeVolume(size, &realBlock);
    imagPart = makeVolume(size, &imagBlock);
    if (realPart == NULL || imagPart == NULL)
    {
        printf("Memory allocation failed\n");
        releaseVolume(realPart, realBlock, size);
        releaseVolume(imagPart, imagBlock, size);
        fclose(inputFile);
        return 1;
    }

    /* Reads the input values */
    for (slice = 0; slice < size; slice++)
    {
        for (row = 0; row < size; row++)
        {
            for (col = 0; col < size; col++)
            {
                fscanf(inputFile, "%f", &realPart[slice][row][col]);
            }
        }
    }
    fclose(inputFile);

    for (slice = 0; slice < size; slice++)
    {
        transform2D(realPart[slice], imagPart[slice], size);
    }

    /* Allocate memory for the transposed volume */
    transposedReal = makeVolume(size, &transposedRealBlock);
    transposedImag = makeVolume(size, &transposedImagBlock);
    if (transposedReal == NULL || transposedImag == NULL)
    {
        printf("Memory allocation failed\n");
        releaseVolume(realPart, realBlock, size);
        releaseVolume(imagPart, imagBlock, size);
        return 1;
    }

    /* Transpose the volume */
    for (slice = 0; slice < size; slice++)
    {
        for (row = 0; row < size; row++)
        {
            for (col = 0; col < size; col++)
            {
                transposedReal[col][row][slice] = realPart[slice][row][col];
                transposedImag[col][row][slice] = imagPart[slice][row][col];
            }
        }
    }

    for (col = 0; col < size; col++)
    {
        for (row = 0; row < size; row++)
        {
            transform1D(transposedReal[col][row], transposedImag[col][row], size);
        }
    }
    printf("Magnitude of frequency spectrum:\n\n");
    for (row = 0; row < size; row++)
    {
        for (col = 0; col < size; col++)
        {
            float re;
            float im;
            float mag;
            re = transposedReal[0][row][col];
            im = transposedImag[0][row][col];
            mag = sqrt(re * re + im * im);
            printf("%8.3f ", mag);
        }
        printf("\n");
    }

    /* Releases all dynamically allocated memory */
    releaseVolume(realPart, realBlock, size);
    releaseVolume(imagPart, imagBlock, size);
    releaseVolume(transposedReal, transposedRealBlock, size);
    releaseVolume(transposedImag, transposedImagBlock, size);

    return 0;
}

