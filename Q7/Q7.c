/*
    Name: Aarish Ifham
    Roll No: 26K-2509
    Section: BDS-1A

    Question 7: Geometric Convex Hull Engine

    Description:
    This program reads 2D points from points.txt, dynamically stores
    them in an array of Dot structures, and finds the convex hull.
    The hull edges are stored as Line structures and their lengths
    are calculated to find the total perimeter.
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Structure for a dot */
typedef struct
{
    int type;      /*0 for dot*/
    double x;
    double y;
} Dot;

/* Structure for a line */
typedef struct
{
    int type;       /*1 for line*/
    double x1, y1;
    double x2, y2;
} Line;

/* Sorts points according to x-coordinate, then the y-coordinate */
int comparePoints(const void *a, const void *b)
{
    Dot *p1 = (Dot *)a;
    Dot *p2 = (Dot *)b;

    if (p1->x < p2->x) return -1;
    if (p1->x > p2->x) return 1;
    if (p1->y < p2->y) return -1;
    if (p1->y > p2->y) return 1;
    return 0;
}

/* Finds the cross product to check the turn direction */
double crossProduct(Dot a, Dot b, Dot c)
{
    return (b.x - a.x) * (c.y - a.y) -
           (b.y - a.y) * (c.x - a.x);
}

/* Calculates the length of a line */
double calculateProperty(Line *line, int propertyType)
{
    if (propertyType == 1)
    {
        return sqrt((line->x2 - line->x1) * (line->x2 - line->x1) +
                    (line->y2 - line->y1) * (line->y2 - line->y1));
    }
    return 0;
}

Line *computeConvexHull(const Dot *points, int n, int *hullEdgeCount)
{
    Dot *sortedPoints;
    Dot *hullPoints;
    Line *hullLines;
    int i, k, hullCount;

    *hullEdgeCount = 0;

    sortedPoints = (Dot *)malloc(n * sizeof(Dot));
    hullPoints = (Dot *)malloc((2 * n) * sizeof(Dot));

    if (sortedPoints == NULL || hullPoints == NULL)
    {
        free(sortedPoints);
        free(hullPoints);
        return NULL;
    }

    for (i = 0; i < n; i++)
        sortedPoints[i] = points[i];

    qsort(sortedPoints, n, sizeof(Dot), comparePoints);

    /* Builds lower half of the hull */
    k = 0;
    for (i = 0; i < n; i++)
    {
        while (k >= 2 && crossProduct(hullPoints[k-2], hullPoints[k-1], sortedPoints[i]) <= 0)
            k--;
        hullPoints[k++] = sortedPoints[i];
    }

    /* Builds upper half of the hull */
    hullCount = k;
    for (i = n - 2; i >= 0; i--)
    {
        while (k > hullCount && crossProduct(hullPoints[k-2], hullPoints[k-1], sortedPoints[i]) <= 0)
            k--;
        hullPoints[k++] = sortedPoints[i];
    }

    if (k > 1)
        k--;  

    hullCount = k;
    hullLines = (Line *)malloc(hullCount * sizeof(Line));

    if (hullLines == NULL)
    {
        free(sortedPoints);
        free(hullPoints);
        return NULL;
    }

    /* Convert hull points into line edges */
    for (i = 0; i < hullCount; i++)
    {
        int next = (i + 1) % hullCount;
        hullLines[i].type = 1;
        hullLines[i].x1 = hullPoints[i].x;
        hullLines[i].y1 = hullPoints[i].y;
        hullLines[i].x2 = hullPoints[next].x;
        hullLines[i].y2 = hullPoints[next].y;
    }

    *hullEdgeCount = hullCount;
    free(sortedPoints);
    free(hullPoints);
    return hullLines;
}

int main()
{
    FILE *file;
    Dot *points;
    Line *hullEdges;
    int n, i, edgeCount;
    double totalPerimeter = 0;

    /* Opens the input file */
    file = fopen("points.txt", "r");
    if (file == NULL)
    {
        printf("Error: Could not open points.txt\n");
        return 1;
    }

    /* Reads number of points */
    if (fscanf(file, "%d", &n) != 1 || n < 3)
    {
        printf("Error: Invalid number of points. N must be at least 3.\n");
        fclose(file);
        return 1;
    }

    /* Dynamically allocates the Dot array */
    points = (Dot *)malloc(n * sizeof(Dot));
    if (points == NULL)
    {
        printf("Memory allocation failed.\n");
        fclose(file);
        return 1;
    }

    /* Reads all coordinates from the CSV file */
    for (i = 0; i < n; i++)
    {
        points[i].type = 0;
        if (fscanf(file, " %lf , %lf", &points[i].x, &points[i].y) != 2)
        {
            printf("Error: Invalid coordinate at point %d.\n", i + 1);
            free(points);
            fclose(file);
            return 1;
        }
    }
    fclose(file);

    printf("GEOMETRIC CONVEX HULL ENGINE\n");
    printf("----------------------------\n");
    printf("Total input points: %d\n\n", n);

    hullEdges = computeConvexHull(points, n, &edgeCount);
    if (hullEdges == NULL)
    {
        printf("Could not calculate convex hull.\n");
        free(points);
        return 1;
    }

    printf("CONVEX HULL EDGES\n");
    printf("-----------------\n");

    /* Displays each edge and calculates its length */
    for (i = 0; i < edgeCount; i++)
    {
        double edgeLength;
        edgeLength = calculateProperty(&hullEdges[i], 1);
        totalPerimeter += edgeLength;

        printf("Edge %d: (%.4f, %.4f) to (%.4f, %.4f)\n",
               i + 1, hullEdges[i].x1, hullEdges[i].y1,
               hullEdges[i].x2, hullEdges[i].y2);
        printf("        Length = %.4f\n", edgeLength);
    }

    printf("\nTotal perimeter of convex hull = %.4f\n", totalPerimeter);

    /* Frees all dynamically allocated memory */
    free(hullEdges);
    free(points);

    return 0;
}
