/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_number_handler_utils.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marisous <marisous@student.42lisb...>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 17:00:43 by marisous          #+#    #+#             */
/*   Updated: 2026/12/19 17:06:00 by marisous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	handle_zero_case(long long nb, t_format *fconf, t_fnum *fnum)
{
	if (nb == 0)
	{
		fnum->prenum = ft_strdup("");
		if (fnum->prenum == NULL)
			return (-1);
		fnum->len_prenum = 0;
		if (fconf->prec == 0)
			fnum->num = ft_strdup("");
		if (ft_tolower(fconf->opt) == 'x' && fconf->flag & FLAG_HASH)
			fnum->num = ft_strdup("0");
		if ((ft_tolower(fconf->opt) == 'x' && fconf->flag & FLAG_HASH)
			|| !fconf->prec)
		{
			if (fnum->num == NULL)
				return (-1);
			fnum->len_num = ft_strlen(fnum->num);
			fnum->nspaces = fconf->width - (fconf->width > 0);
			return (1);
		}
	}
	return (0);
}
