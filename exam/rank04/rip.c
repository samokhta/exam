#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int check_rip(char *str)
{
	int	i;
	int	is_open;

	i = 0;
	is_open = 0;
	while (str[i])
	{
		if (is_open == 0 && str[i] == ')')
			return (1);
		if (str[i] == '(')
			is_open++;
		if (str[i] == ')')
			is_open--;
		i++;
	}
	if (is_open == 0)
		return (0);
	else
		return (1);
}

void	rip(int index, int len, char *str)
{
	char	save;

	if (index == len)
	{
		if (check_rip(str) == 0)
			printf("%s\n", str);
		return ;
	}
	save = str[index];
	rip(index + 1, len, str);
	str[index] = ' ';
	rip(index + 1, len, str);
	str[index] = save;
}

int	is_valid(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '(' || str[i] == ')')
			i++;
		else
			return (1);
	}
	return (0);
}

int main(int ac, char **av)
{
	int	len;

	len = 0;
	if (ac != 2)
		return (1);
	if (is_valid(av[1]) != 0)
		return (1);
	while (av[1][len])
		len++;
	rip(0, len, av[1]);
	return (0);
}
