/* 
    Name: Aarish Ifham
    Roll No: 26K-2509
    Section: BDS-1A
    Question 6: First N taxicab numbers
   Idea: test candidate = 1, 2, 3, ... one by one (so there is NO fixed upper limit).
   For each candidate we look for pairs left <= right with left^3 + right^3 = candidate using two
   pointers (left from the left, right from the right). When a candidate has at least two
   different pairs it is a taxicab number. We stop after N of them.      */

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    int targetCount, numbersFound = 0;
    unsigned long long candidate = 0, left, right, maxRight = 1, cubeTotal;
    unsigned long long firstLeft[2], firstRight[2];     /* first two pairs found */
    int matchingPairs;
  
    if (argc != 2)
    {
        printf("Usage: %s N\n", argv[0]);
        return 1;
    }
    targetCount = atoi(argv[1]);
    if (targetCount < 1)
    {
        printf("Error: N must be at least 1.\n");
        return 1;
    }
    while (numbersFound < targetCount)
    {
        candidate++;
        while ((maxRight + 1) * (maxRight + 1) * (maxRight + 1) <= candidate){
            maxRight++;
        }
        matchingPairs = 0;
        left = 1;
        right = maxRight;
        while (left <= right)
        {
            cubeTotal = left * left * left + right * right * right;
            if (cubeTotal == candidate)
            {
                if (matchingPairs < 2)
                {
                    firstLeft[matchingPairs] = left;
                    firstRight[matchingPairs] = right;
                }
                matchingPairs++;
                left++;
                right--;
            }
            else if (cubeTotal < candidate)
                left++;
            else
                right--;
        }
        if (matchingPairs >= 2)
        {
            numbersFound++;
            printf("%d. %llu = %llu^3 + %llu^3 = %llu^3 + %llu^3\n",
                   numbersFound, candidate, firstLeft[0], firstRight[0], firstLeft[1], firstRight[1]);
        }
    }
    return 0;
}

