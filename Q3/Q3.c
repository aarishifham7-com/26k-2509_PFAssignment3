/*
    Name: Aarish Ifham
    Roll No: 26K-2509
    Section: BDS-1A

    Question 3: Polymorphic Geometry Engine

    Description:
    This program demonstrates polymorphism in C using void pointers.
    Different geometric shapes are stored in a single void pointer array.
    A common function calculates the area, perimeter/length, or distance
    from the origin depending on the type of shape.
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Structure for a dot */
typedef struct
{
    int shapeType;
    float x, y;
} Dot;

/* Structure for a line */
typedef struct
{
    int shapeType;
    float x1, y1;
    float x2, y2;
} Line;

/* Structure for a triangle */
typedef struct
{
    int shapeType;
    float x1, y1;
    float x2, y2;
    float x3, y3;
} Triangle;

/* Structure for a square */
typedef struct
{
    int shapeType;
    float x, y;
    float side;
} Square;

/* Structure for a rectangle */
typedef struct
{
    int shapeType;
    float x, y;
    float width;
    float height;
} Rectangle;

/* calculates the distance between two points */
float pointDistance(float x1, float y1, float x2, float y2)
{
    return sqrt((x1-x2)*(x1-x2) + (y1-y2)*(y1-y2));
}

/* calculates the required valueType of a shape */
float getShapeValue(void *shapeData, int valueType)
{
    int shapeType;
    shapeType = *(int *)shapeData;
    /* Dot */
    if(shapeType == 0)
    {
        Dot *dotShape;
        dotShape = (Dot *)shapeData;
        if(valueType == 2)
            return pointDistance(dotShape->x, dotShape->y, 0, 0);
        else
            return 0;
    }

    /* Line */
    else if(shapeType == 1)
    {
        Line *lineShape;
        lineShape = (Line *)shapeData;
        if(valueType == 1)
        {
            return pointDistance(lineShape->x1,lineShape->y1,lineShape->x2,lineShape->y2);
        }
        else if(valueType == 2)
        {
            return pointDistance((lineShape->x1+lineShape->x2)/2,
                            (lineShape->y1+lineShape->y2)/2,
                            0,0);
        }
        else
            return 0;
    }

    /* Triangle */
    else if(shapeType == 2)
    {
        Triangle *triangleShape;
        triangleShape = (Triangle *)shapeData;
        if(valueType == 0)
        {
            float area;
            /* Calculates triangle area */
            area = triangleShape->x1*(triangleShape->y2-triangleShape->y3)
                 + triangleShape->x2*(triangleShape->y3-triangleShape->y1)
                 + triangleShape->x3*(triangleShape->y1-triangleShape->y2);
            if(area < 0)
                area = -area;
            return area/2;
        }
        else if(valueType == 1)
        {
            /* Calculates triangle perimeter */
            return pointDistance(triangleShape->x1,triangleShape->y1,triangleShape->x2,triangleShape->y2)
                 + pointDistance(triangleShape->x2,triangleShape->y2,triangleShape->x3,triangleShape->y3)
                 + pointDistance(triangleShape->x3,triangleShape->y3,triangleShape->x1,triangleShape->y1);
        }
        else
        {
            /* Calculate centroid distance from origin */
            return pointDistance((triangleShape->x1+triangleShape->x2+triangleShape->x3)/3,
                            (triangleShape->y1+triangleShape->y2+triangleShape->y3)/3,
                            0,0);
        }
    }

    /* Square */
    else if(shapeType == 3)
    {
        Square *squareShape;
        squareShape = (Square *)shapeData;
        if(valueType == 0)
            return squareShape->side * squareShape->side;
        else if(valueType == 1)
            return 4 * squareShape->side;
        else
            return pointDistance(squareShape->x + squareShape->side/2,
                            squareShape->y + squareShape->side/2,
                            0,0);
    }

    /* Rectangle */
    else if(shapeType == 4)
    {
        Rectangle *rectangleShape;
        rectangleShape = (Rectangle *)shapeData;
        if(valueType == 0)
            return rectangleShape->width * rectangleShape->height;
        else if(valueType == 1)
            return 2 * (rectangleShape->width + rectangleShape->height);
        else
            return pointDistance(rectangleShape->x + rectangleShape->width/2,
                            rectangleShape->y + rectangleShape->height/2,
                            0,0);
    }

    /* Invalid shape shapeType */
    return -1;
}

int main()
{
    void *shapeList[5];

    /*  Name of shapes */
    char *shapeNames[5] =
    {
        "Dot",
        "Line",
        "Triangle",
        "Square",
        "Rectangle"
    };
    int index;
    Dot *dotShape;
    Line *lineShape;
    Triangle *triangleShape;
    Square *squareShape;
    Rectangle *rectangleShape;

    /* Dynamically allocates memory for every shape */
    dotShape = (Dot *)malloc(sizeof(Dot));
    lineShape = (Line *)malloc(sizeof(Line));
    triangleShape = (Triangle *)malloc(sizeof(Triangle));
    squareShape = (Square *)malloc(sizeof(Square));
    rectangleShape = (Rectangle *)malloc(sizeof(Rectangle));

    /* Check whether memory allocation was successful or not */
    if(dotShape == NULL || lineShape == NULL || triangleShape == NULL ||
       squareShape == NULL || rectangleShape == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    /* Initializes Dot */
    dotShape->shapeType = 0;
    dotShape->x = 3;
    dotShape->y = 4;

    /* Initializes Line */
    lineShape->shapeType = 1;
    lineShape->x1 = 0;
    lineShape->y1 = 0;
    lineShape->x2 = 6;
    lineShape->y2 = 8;

    /* Initializes Triangle */
    triangleShape->shapeType = 2;
    triangleShape->x1 = 0;
    triangleShape->y1 = 0;
    triangleShape->x2 = 4;
    triangleShape->y2 = 0;
    triangleShape->x3 = 0;
    triangleShape->y3 = 3;

    /* Initializes Square */
    squareShape->shapeType = 3;
    squareShape->x = 1;
    squareShape->y = 1;
    squareShape->side = 5;

    /* Initializes Rectangle */
    rectangleShape->shapeType = 4;
    rectangleShape->x = 2;
    rectangleShape->y = 2;
    rectangleShape->width = 6;
    rectangleShape->height = 3;

    shapeList[0] = dotShape;
    shapeList[1] = lineShape;
    shapeList[2] = triangleShape;
    shapeList[3] = squareShape;
    shapeList[4] = rectangleShape;

    /* Displays the properties of every shape */
    for(index = 0; index < 5; index++)
    {
        printf("%s\n", shapeNames[index]);
        printf("Area = %.2f\n",
               getShapeValue(shapeList[index],0));
        printf("Perimeter/Length = %.2f\n",
               getShapeValue(shapeList[index],1));
        printf("Distance = %.2f\n\n",
               getShapeValue(shapeList[index],2));
    }

    /* Frees all dynamically allocated memory */
    for(index = 0; index < 5; index++)
    {
        free(shapeList[index]);
    }

    return 0;
}

