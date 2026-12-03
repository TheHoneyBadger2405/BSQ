/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmadeira <dmadeira@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/23 22:37:34 by dmadeira          #+#    #+#             */
/*   Updated: 2026/09/23 23:24:54 by dmadeira         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

char	*read_file(char *filename);
char	*check_chars(char *file, char *chars);
int		check_valid(char *file, char *chars);
int		calc_col(char *file);
int		calc_row(char *file);
int		**map_array(int *size);
int		**fill_map_array(int **grid, char *file, int *size, char *chars);
int		calc_map_array(int **grid, int *size);
int		*max_sqr_loc(int *res, int **grid, int *size);
void	print_map(int *res, int **grid, int *size, char *chars);

void	process_map(char *file, char *chars)
{
	int	size[2];
	int	**grid;
	int	res[3];

	size[0] = calc_col(file);
	size[1] = calc_row(file);
	grid = map_array(size);
	fill_map_array(grid, file, size, chars);
	calc_map_array(grid, size);
	res[0] = 0;
	max_sqr_loc(res, grid, size);
	print_map(res, grid, size, chars);
}

void	process_file(char *filename)
{
	char	*file;
	char	chars[3];

	file = read_file(filename);
	if (!file)
	{
		write(1, "map error\n", 10);
		return ;
	}
	check_chars(file, chars);
	if (!check_valid(file, chars))
		write(1, "map error\n", 10);
	else
		process_map(file, chars);
	free(file);
}

int	main(int argc, char **argv)
{
	int	i;

	if (argc < 2)
		return (0);
	i = 1;
	while (i < argc)
	{
		process_file(argv[i]);
		i++;
	}
	return (0);
}
