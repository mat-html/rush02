/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dictionary.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzahirjo <mzahirjo@student.42vienna.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/15 13:58:08 by mzahirjo          #+#    #+#             */
/*   Updated: 2026/02/15 14:18:02 by mzahirjo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "f.h"

int	count_valid_entries(char *filename)
{
	int		fd;
	int		count;
	char	c;
	int		new_line;

	count = 0;
	new_line = 1;
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (-1);
	while (read(fd, &c, 1) > 0)
	{
		if (new_line && (c >= '0' && c <= '9'))
		{
			count++;
			new_line = 0;
		}
		if (c == '\n')
			new_line = 1;
	}
	close(fd);
	return (count);
}

void	skip_to_colon(int fd)
{
	char	c;

	while (read(fd, &c, 1) > 0)
	{
		if (c == ':')
			break ;
	}
}

void	set_entry(int fd, t_dict *entry)
{
	char	c;
	char	temp[1024];
	int		i;

	i = 0;
	while (read(fd, &c, 1) > 0 && (c >= '0' && c <= '9'))
		if (i < 1023)
			temp[i++] = c;
	temp[i] = '\0';
	entry.key = ft_strdup(temp);
	skip_to_colon(fd);
	while (read(fd, &c, 1) > 0 && c == ' ')
	{
	}
	i = 0;
	while (c != '\n' && c != '\0' && i < 1023)
	{
		temp[i++] = c;
		if (read(fd, &c, 1) <= 0)
			break ;
	}
	while (i > 0 && temp[i - 1] == ' ')
		i--;
	temp[i] = '\0';
	entry.value = ft_strdup(temp);
}

t_dict	*parse_dict(char *filename)
{
	t_dict	*dict;
	int		count;
	int		i;
	int		fd;

	count = count_valid_entries(filename);
	if (count <= 0)
		return (NULL);
	dict = malloc(sizeof(t_dict) * (count + 1));
	if (!dict)
		return (NULL);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (NULL);
	i = 0;
	while (i < count)
		set_entry(fd, &dict[i++]);
	dict[i].key = NULL;
	close(fd);
	return (dict);
}
