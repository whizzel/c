#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main()
{
    int n, temp, i, j, a[50];
    int sync_pipe[2];
    char signal = 'x';

    printf("Enter number of elements (max 50): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 50)
    {
        printf("Invalid number of elements. Enter a value from 1 to 50.\n");
        return 1;
    }

    printf("Enter elements: ");
    for (i = 0; i < n; i++)
        scanf("%d", &a[i]);

    if (pipe(sync_pipe) == -1)
    {
        perror("Pipe failed");
        return 1;
    }

    int parent_pid = getpid();
    int pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        return 1;
    }
    else if (pid == 0)
    {
        close(sync_pipe[0]);
        printf("\nChild process\n");
        printf("PPID before parent termination: %d\n", getppid());
        fflush(stdout);

        /* Tell the parent that the original PPID has been printed. */
        write(sync_pipe[1], &signal, 1);
        close(sync_pipe[1]);

        sleep(2);
        printf("PPID after parent termination: %d\n", getppid());

        for (i = 0; i < n; i++)
        {
            for (j = 0; j < n - i - 1; j++)
            {
                if (a[j] > a[j + 1])
                {
                    temp = a[j];
                    a[j] = a[j + 1];
                    a[j + 1] = temp;
                }
            }
        }

        printf("Sorted numbers: ");
        for (i = 0; i < n; i++)
            printf("%d ", a[i]);

        printf("\nChild process completed.\n");
    }
    else
    {
        close(sync_pipe[1]);
        read(sync_pipe[0], &signal, 1);
        close(sync_pipe[0]);

        printf("\nParent process\n");
        printf("Parent PID: %d\n", parent_pid);
        printf("Child PID: %d\n", pid);
        printf("Parent process terminating.\n");
        fflush(stdout);
        exit(0);
    }

    return 0;
}

/*
Practical 4 - Orphan Process
Steps to Execute:

gcc Chit04_Orphan_Process.c -o p4
./p4

1. Compile the C program using GCC.
2. Execute the program.
3. Observe the original parent PID and the child's PPID.
4. The parent terminates after the child reports its original PPID.
5. After a short delay, the child displays its new PPID after being adopted by init/systemd or a subreaper.
6. Enter between 1 and 50 elements.
*/
