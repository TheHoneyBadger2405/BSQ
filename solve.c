/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   solve.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmadeira <dmadeira@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/23 22:37:43 by dmadeira          #+#    #+#             */
/*   Updated: 2026/09/23 22:38:12 by dmadeira         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

int	*max_sqr_loc(int *res, int **grid, int *size)
{
	int	x;
	int	y;

	x = 0;
	y = 0;
	while (y < size[1])
	{
		while (x < size[0])
		{
			if (grid[y][x] > res[0])
			{
				res[0] = grid[y][x];
				res[1] = x;
				res[2] = y;
			}
			x++;
		}
		y++;
		x = 0;
	}
	return (res);
}

int	ft_min(int a, int b, int c)
{
	if (a > b)
		a = b;
	if (a > c)
		a = c;
	return (a);
}

int	calc_map_array(int **grid, int *size)
{
	int	y;
	int	x;

	y = 1;
	while (y < size[1])
	{
		x = 1;
		while (x < size[0])
		{
			if (grid[y][x] > 0)
			{
				grid[y][x] = 1 + ft_min(grid[y - 1][x],
						grid[y][x - 1], grid[y - 1][x - 1]);
			}
			x++;
		}
		y++;
	}
	return (0);
}
