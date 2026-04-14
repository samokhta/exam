#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void	swap(char **set, int index_a, int index_b)
{
	char	*save;

	if (index_a == index_b)
		return ;
	save = set[index_a];
	set[index_a] = set[index_b];
	set[index_b] = save;
}

void	bubblesort(char **set)
{
	int	i;

	i = 0;
	while (set[i + 1])
	{
		if (atoi(set[i]) > atoi(set[i + 1]))
		{
			swap(set, i, i + 1);
			i = 0;
		}
		i++;
	}
}

void	print_set(char **set)
{
	int	i;

	i = 1;
	while (set[i])
	{
		printf("%s ", set[i]);
		i++;
	}
	printf("\n");
}

void	permutation(char **set, int size, int index)
{
	int	i;

	if (index == size)
	{
		print_set(set);
		return ;
	}
	i = index;
	while (i < size)
	{
		swap(set, index, i);
		permutation(set, size, index + 1);
		swap(set, index, i);
		i++;
	}
}

int	main(int ac, char **av)
{
	if (ac < 2)
		return (1);
	bubblesort(av);
	permutation(av, ac, 1);
	return (0);
}
