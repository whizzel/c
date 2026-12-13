#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main()
{
    int n, head, i, j;
    int request[50], visited[50] = {0};
    int min, pos, distance;
    long long total_seek = 0;

    printf("Enter number of requests (1-50): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 50)
    {
        printf("Invalid number of requests. Enter a value from 1 to 50.\n");
        return 1;
    }

    printf("Enter request queue (non-negative cylinder numbers): ");
    for (i = 0; i < n; i++)
    {
        if (scanf("%d", &request[i]) != 1 || request[i] < 0)
        {
            printf("Invalid request value.\n");
            return 1;
        }
    }

    printf("Enter initial head position: ");
    if (scanf("%d", &head) != 1 || head < 0)
    {
        printf("Invalid head position.\n");
        return 1;
    }

    printf("Seek Sequence: ");
    for (i = 0; i < n; i++)
    {
        min = INT_MAX;
        pos = -1;

        for (j = 0; j < n; j++)
        {
            if (visited[j] == 0)
            {
                distance = abs(head - request[j]);
                if (distance < min)
                {
                    min = distance;
                    pos = j;
                }
            }
        }

        printf("%d ", request[pos]);
        total_seek += min;
        visited[pos] = 1;
        head = request[pos];
    }

    printf("\nTotal Seek Movement = %lld cylinders\n", total_seek);
    return 0;
}

/*
SAMPLE INPUT:

Number of requests: 8
Request queue: 98 183 37 122 14 124 65 67
Initial head position: 53

EXPECTED OUTPUT:
Seek Sequence: 65 67 37 14 98 122 124 183
Total Seek Movement = 236 cylinders
*/

/*
Practical 10 - SSTF Disk Scheduling Algorithm
Steps to Execute:

gcc Chit10_SSTF_Disk_Scheduling.c -o p10
./p10

1. Compile the program using GCC.
2. Execute the program.
3. Enter the number of disk requests (1 to 50).
4. Enter the disk request sequence.
5. Enter the initial head position.
6. Observe the SSTF seek sequence and total seek movement.
*/
