#include <stdlib.h>
#include <stdio.h>

typedef struct s_map
{
	int width, height;
	char empty, obst, full;
	char **map;
} t_map;

int	min3(int a, int b, int c)
{
	if (a > b)
	{
		if (b > c)
			return c;
		return b;
	}
	else
	{
		if (a > c)
			return c;
		return a;
	}
}

int	ft_strlen(char *str)
{
	int i = 0;
	if (!str)
		return 0;
	while (str[i])
		i++;
	return (i);
}

int	ft_atoi(char *str) //skip les espaces et check que c bien un nombre, sinn retourne -1
{
	int	i = 0;
	int	res = 0;
	while (str[i] == ' ')
		i++;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return -1;
		res = res * 10 + (str[i] - '0');
		i++;
	}
	return res;
}

void	free_map(t_map *map)
{
	if (map == NULL)
		return;
	if (map->map == NULL)
	{
		free(map);
		return;
	}
	for (int y = 0; y < map->height; y++)
		free(map->map[y]);
	free(map->map);
	free(map);
}

void	print_map(t_map *map)
{
	int	y = 0;
	while (y < map->height)
	{
		fprintf(stdout, "%s\n", map->map[y]);
		y++;
	}
}

void	solve_bsq(t_map *map)
{
	int	**dp = malloc(sizeof(int *) * map->height);
	if (!dp)
		return ;
	for (int y = 0; y < map->height; y++)
	{
		dp[y] = malloc(sizeof(int) * map->width);
		if (!dp[y])
		{
			for (int i = 0; i < y; i++)
				free(dp[i]);
			free(dp);
			return;
		}
	}

	int max_size = 0, best_x = 0, best_y = 0;
	for (int y = 0; y < map->height; y++)
	{
		for (int x = 0; x < map->width; x++)
		{
			if (map->map[y][x] == map->obst)
				dp[y][x] = 0;
			else if (x == 0 || y == 0)
				dp[y][x] = 1;
			else
				dp[y][x] = min3(dp[y - 1][x], dp[y][x - 1], dp[y - 1][x - 1]) + 1;

			if (dp[y][x] > max_size)
			{
				max_size = dp[y][x];
				best_x = x;
				best_y = y;
			}
		}
	}

	int start_x = best_x - max_size + 1;
	int start_y = best_y - max_size + 1;
	for (int y = 0; y < max_size; y++)
	{
		for (int x = 0; x < max_size; x++)
			map->map[start_y + y][start_x + x] = map->full;
	}
	for (int y = 0; y < map->height; y++)
		free(dp[y]);
	free(dp);
}

t_map	*init_map(char *filename)
{
	t_map	*map = malloc(sizeof(t_map));
	if (!map)
		return NULL;
	FILE	*file = NULL;
	if (filename)
		file = fopen(filename, "r");
	else
		file = stdin;
	if (!file)
	{
		free(map);
		return NULL;
	}

	char	*fline = NULL;
	size_t	fbuf = 0;
	ssize_t	flen = 0;
	if (getline(&fline, &fbuf, file) < 0)
	{
		free(fline);
		free(map);
		if (filename)
			fclose(file);
		return NULL;
	}

	flen = ft_strlen(fline);
	if (flen < 4)
	{
		free(fline);
		free(map);
		if (filename)
			fclose(file);
		return NULL;
	}
	
	if (fline[flen - 1] == '\n')
	{
		fline[flen - 1] = '\0';
		flen--;
	}

	map->full = fline[flen - 1];
	map->obst = fline[flen - 2];
	map->empty = fline[flen - 3];
	fline[flen - 3] = '\0';
	map->height = ft_atoi(fline);
	if (map->height == -1)
	{
		free(fline);
		free(map);
		if (filename)
			fclose(file);
		return NULL;
	}
	free(fline);

	map->map = malloc(sizeof(char *) * map->height);
	if (!map->map)
	{
		free(map);
		if (filename)
			fclose(file);
		return NULL;
	}
	for(int y = 0; y < map->height; y++) map->map[y] = NULL;
	for (int y = 0; y < map->height; y++)
	{
		char	*line = NULL;
		size_t	buf = 0;
		ssize_t	len = 0;

		len = getline(&line, &buf, file);
		if (len < 0)
		{
			free(line);
			free_map(map);
			if (filename)
				fclose(file);
			return NULL;
		}
		if (line[len - 1] == '\n')
		{
			line[len -1] = '\0';
			len--;
		}
		if (y == 0)
			map->width = len;
		map->map[y] = line;
	}
	if (filename)
		fclose(file);
	return map;
}

int	validate_map(t_map *map)
{
	if (map == NULL)
		return 1;
	if (map->height == 0 || map->width == 0)
		return 1;
	if (map->empty == map->full || map->empty == map->obst || map->obst == map->full) 
		return 1;
	for (int y = 0; y < map->height; y++)
	{
		if (ft_strlen(map->map[y]) != map-> width)
			return 1;
		for (int x = 0; map->map[y][x]; x++)
		{
			if (map->map[y][x] != map->obst && map->map[y][x] != map->empty)
				return 1;
		}
	}
	return 0;
}

void	process(char *filename)
{
	t_map	*map = init_map(filename);
	if (!map || validate_map(map) == 1)
	{
		free_map(map);
		fputs("map error\n", stderr);
		return ;
	}
	solve_bsq(map);
	print_map(map);
	free_map(map);
}

int	main(int ac, char **av)
{
	if (ac < 2)
		process(NULL);
	else
	{
		for (int i = 1; i < ac; i++)
			process(av[i]);
	}
	return 0;
}