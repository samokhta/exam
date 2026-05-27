#include <stdlib.h>
#include <stdio.h>

typedef struct s_map
{
	int width, height;
	char empty, obst, full;
	char **map;
} t_map;

int	ft_strlen(char *str)
{
	int i = 0;
	while (str[i] && str)
		i++;
	return (i);
}

int	ft_atoi(char *str)
{

}

void	free_map(t_map *map)
{

}

void	print_map(t_map *map)
{

}

void	solve_bsq(t_map *map)
{

}

t_map	*init_map(char *filename)
{
	t_map	*map = malloc(sizeof(t_map));
	if (!map)	return NULL;

	FILE 	*file;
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
	size_t	fbuf_size = 0;
	if (getline(&fline, &fbuf_size, file) < 0)
	{
		free(fline);
		free(map);
		if (filename)
			fclose(file);
		return NULL;
	}

	int	flen = ft_strlen(fline);
	if (flen < 4 || fline[flen - 1] != '\n')
	{
		free(fline);
		free(map);
		if (filename)
			fclose(file);
		return NULL;
	}
	fline[flen] = '\0';
	map->full = fline[flen- 1];
	map->obst = fline[flen- 2];
	map->empty = fline[flen - 3];
	fline[flen - 3] = '\0';
	int	i = 0;
	while (fline[i] == ' ')
		i++;
	while (fline[i])
	{
		if (fline[i] < '0' || fline[i] > '9')
		{
			free(fline);
			free(map);
			if (filename)
				fclose(file);
			return NULL;
		}
		i++;
	}
	map->height = ft_atoi(fline);
	free(fline);
	flen = ft_strlen(fline);
	map->map = malloc(sizeof(char *) * map->height);
	if (!map->map)
	{
		free(fline);
		free(map);
		if (filename)
			fclose(file);
		return NULL;
	}
	for (size_t y = 0; y < map->height; y++)
	{
		char	*line = NULL;
		size_t	buf_size = 0;
		if (getline(&line, &buf_size, file) < 0)
		{
			free(fline);
			free_map(map);
			if (filename)
				fclose(file);
			return NULL;
		}
		int	len = ft_strlen(line);
		if (len > 0 && line[len - 1] == '\n')
			line[len - 1] = '\0';
		if (y == 0)
			map->width = len;
		else
		{
			if (len != map->width)
			{
				free(fline);
				free_map(map);
				if (filename)
					fclose(file);
				return NULL;
			}
		}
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