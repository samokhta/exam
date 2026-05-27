#include <stdlib.h>
#include <stdio.h>

typedef struct s_map
{
	int width, height;
	char empty, obst, full;
	char **map;
} t_map;

size_t	ft_strlen(char *str)
{
	size_t i = 0;
	while (str[i] && str)
		i++;
	return (i);
}

int	ft_atoi(char *str) //skip les espaces et check que c bien un nombre, sinn retourne -1
{

}

void	free_map(t_map *map)
{

}

void	print_map(t_map *map)
{
	int	y = 0;
	while (y < map->height)
	{
		fprintf(stdout, "%s\n", map[y]);
		y++;
	}
}

void	solve_bsq(t_map *map)
{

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
	size_t	flen = 0;
	if (getline(&fline, &fbuf, file) < 0)
	{
		free(fline);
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
		free(map)
		if (filename)
			fclose(file);
		return NULL;
	}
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

}

void	process(char *filename)
{
	t_map	*map = init_map(filename);
	if (!map || validate_map(map) == 1)
	{
		free_map(map);
		fputs(stderr, "map error\n");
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