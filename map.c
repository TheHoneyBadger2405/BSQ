/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmadeira <dmadeira@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/23 22:36:16 by dmadeira          #+#    #+#             */
/*   Updated: 2026/09/23 23:41:21 by dmadeira         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

int	nbr_len(int nb);
int	calc_row(char *file);

int	**map_array(int *size)
{
	int	**grid;
	int	i;

	grid = malloc(size[1] * sizeof(int *));
	if (!grid)
		return (0);
	i = 0;
	while (i < size[1])
	{
		grid[i] = malloc(size[0] * sizeof(int));
		if (!grid[i])
			return (0);
		i++;
	}
	return (grid);
}

int	**fill_map_array(int **grid, char *file, int *size, char *chars)
{
	int	i;
	int	x;
	int	y;

	i = nbr_len(calc_row(file)) + 4;
	y = 0;
	while (y < size[1])
	{
		x = 0;
		while (x < size[0])
		{
			if (file[i] == chars[0])
				grid[y][x] = 1;
			else if (file[i] == chars[1])
				grid[y][x] = 0;
			x++;
			i++;
		}
		i++;
		y++;
	}
	return (grid);
}

void	print_map(int *res, int **grid, int *size, char *chars)
{
	int	x;
	int	y;

	x = 0;
	y = 0;
	while (y < size[1])
	{
		while (x < size[0])
		{
			if (grid[y][x] == 0)
				write(1, &chars[1], 1);
			else if ((y <= res[2] && y > res[2] - res[0])
				&& (x <= res[1] && x > res[1] - res[0]))
				write(1, &chars[2], 1);
			else
				write(1, &chars[0], 1);
			x++;
		}
		x = 0;
		y++;
		write(1, "\n", 1);
	}
}
