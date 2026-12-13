
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main()
{
    int n, a[50], i, j, temp;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements: ");
    for(i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }

    int pid = fork();

    if(pid == 0)
    {
        printf("\nChild Process\n");

        for(i = 0; i < n; i++)
        {
            for(j = 0; j < n-i-1; j++)
            {
                if(a[j] > a[j+1])
                {
                    temp = a[j];
                    a[j] = a[j+1];
                    a[j+1] = temp;
                }
            }
        }

        printf("Sorted numbers: ");
        for(i = 0; i < n; i++)
        {
            printf("%d ", a[i]);
        }

        printf("\nChild process terminated.\n");
        exit(0);
    }
    else if(pid > 0)
    {
        printf("\nParent Process\n");
        printf("Parent PID: %d\n", getpid());
        printf("Child PID: %d\n", pid);
        printf("Parent sleeping for 30 seconds...\n");

        sleep(30);

        printf("Parent process ending.\n");
    }
    else
    {
        printf("Fork failed!\n");
    }

    return 0;
}
//for linux alligment
//sed -i 's/\r$//' Chit02_Zombie_Process.c

/*
1. Use the following commands to check the files and compiler:
   ls
   gcc --version

6. If GCC is not installed, execute:
   sudo apt update
   sudo apt install build-essential
*/

/*
Practical 2 - Zombie Process
Steps to Execute:

gcc Chit02_Zombie_Process.c -o p2
./p2

1. Compile the C program using GCC.
2. Execute the generated program.
3. The child process terminates while the parent process remains alive.
4. The terminated child remains in the process table as a zombie until the parent exits or collects its status.
5. To verify the zombie, while the parent is sleeping, open a second terminal and run:

ps -o pid,ppid,stat,cmd -C p2

6. A child process with Z in the STAT column is a zombie.
7. Enter no more than 50 elements, because the array holds at most 50.
*/