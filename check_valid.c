/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_valid.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmadeira <dmadeira@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/23 22:34:16 by dmadeira          #+#    #+#             */
/*   Updated: 2026/09/23 23:41:01 by dmadeira         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

int	nbr_len(int nb);
int	calc_col(char *file);
int	calc_row(char *file);

char	*check_chars(char *file, char *chars)
{
	int	i;

	i = nbr_len(calc_row(file));
	chars[0] = file[i];
	chars[1] = file[i + 1];
	chars[2] = file[i + 2];
	return (chars);
}

int	check_chars_valid(char *chars)
{
	if (chars[0] == chars[1] || chars[0] == chars[2]
		|| chars[1] == chars[2])
		return (0);
	if (chars[0] == '\n' || chars[1] == '\n'
		|| chars[2] == '\n')
		return (0);
	return (1);
}

int	check_rows(char *file)
{
	int	i;
	int	rowlen;
	int	current_len;

	rowlen = calc_col(file);
	i = nbr_len(calc_row(file)) + 4;
	current_len = 0;
	while (file[i])
	{
		if (file[i] == '\n')
		{
			if (current_len != rowlen)
				return (0);
			current_len = 0;
		}
		else
			current_len++;
		i++;
	}
	if (current_len != 0)
		return (0);
	return (1);
}

int	check_map_chars(char *file, char *chars, int i)
{
	char	c;

	while (file[i])
	{
		c = file[i];
		if (c != chars[0] && c != chars[1]
			&& c != chars[2] && c != '\n')
			return (0);
		i++;
	}
	return (1);
}

int	check_valid(char *file, char *chars)
{
	int		i;
	int		header_len;
	char	c;

	header_len = nbr_len(calc_row(file));
	if (calc_row(file) <= 0)
		return (0);
	i = 0;
	while (i < header_len)
	{
		c = file[i];
		if (c < '0' || c > '9')
			return (0);
		i++;
	}
	if (file[header_len + 3] != '\n')
		return (0);
	check_chars(file, chars);
	if (!check_chars_valid(chars))
		return (0);
	if (!check_map_chars(file, chars, header_len + 4))
		return (0);
	if (!check_rows(file))
		return (0);
	return (1);
}
