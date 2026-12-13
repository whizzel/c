#include <stdio.h>

int main()
{
    int f, n, i, j;
    int frames[10], pages[30];
    int faults = 0, next = 0, hit;

    printf("Enter number of frames (1-10): ");
    if (scanf("%d", &f) != 1 || f < 1 || f > 10)
    {
        printf("Invalid frame count. Enter a value from 1 to 10.\n");
        return 1;
    }

    printf("Enter number of pages (1-30): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 30)
    {
        printf("Invalid page count. Enter a value from 1 to 30.\n");
        return 1;
    }

    printf("Enter page reference string: ");
    for (i = 0; i < n; i++)
    {
        if (scanf("%d", &pages[i]) != 1)
        {
            printf("Invalid page reference.\n");
            return 1;
        }
    }

    for (i = 0; i < f; i++)
        frames[i] = -1;

    for (i = 0; i < n; i++)
    {
        hit = 0;
        for (j = 0; j < f; j++)
        {
            if (frames[j] == pages[i])
            {
                hit = 1;
                break;
            }
        }

        if (hit == 0)
        {
            frames[next] = pages[i];
            next = (next + 1) % f;
            faults++;
        }

        printf("\n");
        for (j = 0; j < f; j++)
        {
            if (frames[j] == -1)
                printf("- ");
            else
                printf("%d ", frames[j]);
        }
    }

    printf("\nTotal Page Faults = %d\n", faults);
    return 0;
}

/*
SAMPLE INPUT:

Number of frames: 3
Number of pages: 7
Page reference string: 1 2 3 1 4 5 2

EXPECTED OUTPUT:

1 - -
1 2 -
1 2 3
1 2 3
4 2 3
4 5 3
4 5 2
Total Page Faults = 6
*/

/*
Practical 9 - FIFO Page Replacement Algorithm
Steps to Execute:

gcc Chit09_FIFO_Page_Replacement.c -o p9
./p9

1. Compile the program using GCC.
2. Execute the program.
3. Enter the number of frames (1 to 10).
4. Enter the number of pages (1 to 30).
5. Enter the page reference string.
6. Observe page replacement and total page faults.
*/
