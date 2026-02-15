/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eboualla <eboualla@student.42vienna.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/14 16:16:33 by eboualla          #+#    #+#             */
/*   Updated: 2026/02/15 18:46:52 by eboualla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "f.h"

void	free_dict(t_dict *dict)
{
	int	i;

	if (dict == NULL)
		return ;
	i = 0;
	while (dict[i].key != NULL)
	{
		free(dict[i].key);
		free(dict[i].value);
		i++;
	}
	free(dict);
}

int	valid_int(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '\0')
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}
/*JOVAN maybe to see if it is first word or not you need a flag
     * int first;
    JOVAN*/

char	*get_input_nb(int argc, char **argv)
{
	char	*nb;

	if (argc < 2 || argc > 3)
		return (NULL);
	if (argc == 2)
		nb = argv[1];
	else
		nb = argv[2];
	if (valid_int(nb) == 0)
	{
		write(1, "Error\n", 6);
		return (NULL);
	}
	while (*nb == '0' && *(nb + 1))
		nb++;
	return (nb);
}

int	main(int argc, char *argv[])
{
	char	*nb;
	t_dict	*di;

	nb = get_input_nb(argc, argv);
	if (nb == NULL)
		return (1);
	if (argc == 3)
		di = parse_dict(argv[1]);
	else
		di = parse_dict("numbers.dict");
	if (di == NULL)
	{
		write(1, "Dict Error\n", 11);
		return (1);
	}
	write(1, "\n", 1);
	free_dict(di);
	return (0);
}
/*JOAN's convertor call, before writing a new line and free
 * the memory alllocated for the dictionary
     * first = 1;
     * convert(nb, di, &first);
*JOAN */
