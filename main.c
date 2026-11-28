/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marisous <marisous@student.42lisb...>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 11:12:14 by marisous          #+#    #+#             */
/*   Updated: 2026/11/28 22:41:07 by marisous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include <limits.h>
#include <stdio.h>
#include <printf.h>

int	main(void)
{
	char	*str;
	char	*str2;
	int		aaaa;
	int		b;

	str = "test";
	str2 = NULL;
	b = ft_printf("Test %% [%p] [%p] [%p] [%s] [%c]\n", (void*)ULONG_MAX, str, str2, str2,'0' +256);
	aaaa = printf("Test %% [%p] [%p] [%p] [%s] [%c]\n", (void*)ULONG_MAX, str, str2, str2,'0' +256);
	
	ft_printf("%d %d\n", b, aaaa);
	return (0);
}
