/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmadeira <dmadeira@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/23 22:35:14 by dmadeira          #+#    #+#             */
/*   Updated: 2026/09/23 22:48:34 by dmadeira         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

int	file_len(char *filename)
{
	int		fd;
	int		bytes;
	int		len;
	char	buffer[1024];

	fd = open(filename, O_RDONLY);
	if (fd == -1)
		return (0);
	len = 0;
	bytes = read(fd, buffer, 1024);
	while (bytes > 0)
	{
		len += bytes;
		bytes = read(fd, buffer, 1024);
	}
	close(fd);
	return (len);
}

char	*read_file(char *filename)
{
	int		fd;
	int		len;
	int		bytes;
	char	*file;

	len = file_len(filename);
	if (len <= 0)
		return (0);
	fd = open(filename, O_RDONLY);
	if (fd == -1)
		return (0);
	file = malloc(len + 1);
	if (!file)
		return (0);
	bytes = read(fd, file, len);
	close(fd);
	if (bytes != len)
	{
		free(file);
		return (0);
	}
	file[len] = '\0';
	return (file);
}

int	nbr_len(int nb)
{
	int	i;

	if (nb == 0)
		return (1);
	i = 0;
	while (nb > 0)
	{
		nb /= 10;
		i++;
	}
	return (i);
}

int	calc_row(char *file)
{
	int	i;
	int	row;

	i = 0;
	row = 0;
	while (file[i] && file[i] != '\n')
		i++;
	if (file[i] != '\n')
		return (0);
	i++;
	while (file[i])
	{
		if (file[i] == '\n')
			row++;
		i++;
	}
	return (row);
}

int	calc_col(char *file)
{
	int	col;
	int	i;

	i = nbr_len(calc_row(file)) + 4;
	col = 0;
	while (file[i] && file[i] != '\n')
	{
		col++;
		i++;
	}
	return (col);
}
