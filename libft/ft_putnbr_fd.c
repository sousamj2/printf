/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marisous <marisous@student.42lisb...>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/01 21:39:20 by marisous          #+#    #+#             */
/*   Updated: 2026/12/16 21:21:37 by marisous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_putnbr_fd(int n, int fd)
{
	char	*str;
	int		retval;

	str = ft_itoa(n);
	if (str == NULL)
		return (-1);
	retval = ft_putstr_fd(str, fd);
	free(str);
	if (retval < 0)
		return (-1);
	return (0);
}
