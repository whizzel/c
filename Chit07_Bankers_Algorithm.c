
#include <stdio.h>

int main()
{
    int n, r, i, j;
    int allocation[10][10], max[10][10];
    int need[10][10], available[10], finish[10] = {0};
    int work[10], count = 0, found;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter number of resources: ");
    scanf("%d", &r);

    printf("Enter Allocation Matrix:\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < r; j++)
        {
            scanf("%d", &allocation[i][j]);
        }
    }

    printf("Enter Maximum Matrix:\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < r; j++)
        {
            scanf("%d", &max[i][j]);
        }
    }

    printf("Enter Available Resources:\n");

    for(j = 0; j < r; j++)
    {
        scanf("%d", &available[j]);
        work[j] = available[j];
    }

    // Calculate Need Matrix
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < r; j++)
        {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    // Safety Algorithm
    while(count < n)
    {
        found = 0;

        for(i = 0; i < n; i++)
        {
            if(finish[i] == 0)
            {
                for(j = 0; j < r; j++)
                {
                    if(need[i][j] > work[j])
                        break;
                }

                if(j == r)
                {
                    for(j = 0; j < r; j++)
                    {
                        work[j] += allocation[i][j];
                    }

                    finish[i] = 1;
                    count++;
                    found = 1;
                }
            }
        }

        if(found == 0)
            break;
    }

    if(count == n)
        printf("SAFE\n");
    else
        printf("NOT SAFE\n");

    return 0;
}

/*
========== SAMPLE INPUT ==========

Number of processes:
5

Number of resources:
3

Allocation Matrix:
0 1 0
2 0 0
3 0 2
2 1 1
0 0 2

Maximum Matrix:
7 5 3
3 2 2
9 0 2
2 2 2
4 3 3

Available Resources:
3 3 2

Expected Output:
SAFE

==================================
*/

/*
1. Use the following commands to check the files and compiler:
   ls
   gcc --version

6. If GCC is not installed, execute:
   sudo apt update
   sudo apt install build-essential
*/

/*
Practical 7 - Banker's Algorithm
Steps to Execute:

gcc Chit07_Bankers_Algorithm.c -o p7
./p7

1. Compile the program using GCC.
2. Execute the program.
3. Enter the number of processes and resources.
4. Enter the Allocation Matrix.
5. Enter the Maximum Matrix.
6. Enter the Available Resources.
7. Observe whether the system is in a SAFE or NOT SAFE state.
8. Enter no more than 10 processes and 10 resources, because the arrays hold at most 10 of each.
*/
