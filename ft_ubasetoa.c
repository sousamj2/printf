/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ibasetoa.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marisous <marisous@student.42lisb...>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 19:17:11 by marisous          #+#    #+#             */
/*   Updated: 2026/11/28 21:10:17 by marisous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"

/**
 * @brief Allocates the output buffer and computes the highest power for
 *        the base conversion.
 *
 * Counts the number of digits needed to represent @p n in @p n_base, then
 * allocates a zero-filled buffer of that size (plus the null terminator).
 * Also walks the value to find the largest power of @p n_base that fits,
 * which @c ft_ubasetoa() uses as the starting divisor.
 *
 * @param n       The unsigned value to convert.
 * @param n_base  The numeric base.
 * @param nchars  Out-parameter: total buffer size allocated (digit count + 1
 *                for the null terminator).
 * @param power   Out-parameter: largest power of @p n_base not exceeding
 *                @p n, used as the initial divisor by the caller.
 * @return Pointer to the zero-initialised heap buffer, or @c NULL on
 *         allocation failure.
 */
static char	*ft_ubasetoa_mem(unsigned long long n, int n_base,
					size_t *nchars, unsigned long long *power)
{
	char	*retval;

	*nchars = 1;
	*power = 1;
	if (n == 0)
		(*nchars)++;
	while (n > 0)
	{
		(*nchars)++;
		n /= n_base;
		if (n == 0)
			break ;
		*power *= n_base;
	}
	retval = ft_calloc(*nchars, sizeof(char));
	return (retval);
}

char	*ft_ubasetoa(unsigned long long n, int n_base)
{
	char				*retval;
	size_t				nchars;
	unsigned long long	power;
	size_t				index;

	retval = ft_ubasetoa_mem(n, n_base, &nchars, &power);
	if (retval == NULL)
		return (NULL);
	index = 0;
	while (power > 0)
	{
		retval[index] = '0' + n / power;
		if (retval[index] > '9')
			retval[index] += 39;
		n %= power;
		power /= n_base;
		index++;
	}
	retval[index] = '\0';
	return (retval);
}
