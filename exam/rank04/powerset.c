#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void	print_set(char **av)
{
	int	i;

	i = 2;
	while (av[i])
	{
		if (av[i][0] != 'X')
			printf("%s ", av[i]);
		i++;
	}
	printf("\n");
}

int	check_set(int n, char **av)
{
	int	i;
	int	res;

	i = 2;
	res = 0;
	while (av[i])
	{
		if (av[i][0] != 'X')
			res += atoi(av[i]);
		i++;
	}
	if (res != n)
		return (1);
	else
		return (0);
}

void	powerset(int index, int n, int ac, char **av)
{
	char	save;

	if (index == ac)
	{
		if (check_set(n, av) == 0)
			print_set(av);
		return ;
	}
	save = av[index][0];
	powerset(index + 1, n, ac, av);
	av[index][0] = 'X';
	powerset(index + 1, n, ac, av);
	av[index][0] = save;
}

int	main(int ac, char **av)
{
	int		n;

	if (ac < 4)
		return (1);
	n = atoi(av[1]);
	powerset(2, n, ac, av);
	return (0);
}
