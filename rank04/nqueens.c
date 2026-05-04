#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int *malloc_av(int n)
{
    int *array;

    array = malloc(sizeof(int) * n + 1);
    if (!array)
        return (NULL);
    while (n >= 0)
    {
        array[n] = -1;
        n--;
    }
    return (array);
}

int check_queens(int *array, int n)
{
    int i;
    int j;
    
    i = 0;
    j = 0;
    while (j <= n)
    {
        i = 0;
        while (i <= n)
        {
            if (array[i] == array[j] && i != j)
                return (1);
            if (j + array[j] == i + array[i] && i != j)
                return (1);
            if (j - array[j] == i - array[i] && i != j)
                return (1);
            i++;
        }
        j++;
    }
    return (0);
}

void    print_queens(int *array, int n)
{
    while (n >= 0)
    {
        printf("%d ", array[n]);
        n--;
    }
    printf("\n");
}

void    nqueens(int *array, int n, int y)
{
    int x;

    x = 0;
    if (y == n + 1)
    {
        if (check_queens(array, n) ==  0)
            print_queens(array, n);
        return ;
    }
    while (x <= n)
    {
        array[y] = x;
        nqueens(array, n, y + 1);
        x++;
    }
}

int main(int ac, char **av)
{
    int n;
    int *array;

    if (ac != 2)
        return (1);
    n = atoi(av[1]) - 1;
    if (n <= 2)
        return (printf("\n"), 0);
    array = malloc_av(n);
    if (!array)
        return (2);
    nqueens(array, n, 0);
    free(array);
    return (0);
}
