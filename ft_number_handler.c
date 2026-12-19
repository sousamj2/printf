/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_number_handler.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marisous <marisous@student.42lisb...>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 16:46:23 by marisous          #+#    #+#             */
/*   Updated: 2026/12/19 17:06:13 by marisous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include "libft.h"

/**
 * @brief Frees heap buffers inside a t_fnum and computes total output length.
 *
 * Always frees @c fnum->num, and frees @c fnum->prenum whenever it is non-NULL
 * (all prefixes, including @c "", are heap-allocated).  Returns the sum of
 * digit count, prefix length, zero padding, and space padding written.
 *
 * @param fnum Pointer to the @c t_fnum whose @c num and @c prenum fields are
 *             to be released.
 * @return Total number of characters written for this conversion.
 */
static int	ft_finalize_putnb(t_fnum *fnum, int retval);

/**
 * @brief Populates the prefix fields of a t_fnum for a numeric conversion.
 *
 * Determines and heap-allocates the appropriate prefix string based on the
 * conversion specifier and active flags:
 * - @c 'p' or @c 'x'/'X' with @c FLAG_HASH → @c "0x" (or @c "0X").
 * - Negative @c 'd' or @c 'i' value → @c "-" (and negates @p *nb so the
 *   caller works with the absolute value).
 * - @c FLAG_PLUS active → @c "+".
 * - @c FLAG_SPACE active → @c " ".
 * - Otherwise heap-allocates the empty string @c "".
 *
 * @param nb    Pointer to the value being formatted; negated in place for
 *              negative @c 'd' / @c 'i' conversions.
 * @param fconf Pointer to the parsed format specifier.
 * @param fnum  Pointer to the t_fnum structure whose @c prenum and
 *              @c len_prenum fields are filled in.
 * @return Length of the prefix string written to @c fnum->prenum.
 */
static int	ft_prenum_handler(long long *nb, t_format *fconf, t_fnum *fnum);

/**
 * @brief Builds the numeric string and prefix for a formatted output.
 *
 * Resets @c nzeros and @c nspaces, then delegates zero-value edge cases to
 * handle_zero_case().  Otherwise calls ft_prenum_handler() to set the
 * sign/prefix and converts the absolute value to base 16 (for @c p, @c x,
 * @c X) or base 10 (for all other numeric specifiers) using ft_ubasetoa().
 * For @c 'X' the prefix and digit string are upper-cased in place via
 * ft_striter().
 *
 * @param nb    The value to format.
 * @param fconf Pointer to the parsed format specifier.
 * @param fnum  Pointer to the t_fnum structure that receives the results;
 *              @c num and @c len_num are set by this function.
 */
static int	formated_number(long long nb, t_format *fconf, t_fnum *fnum);

static int	ft_prenum_handler(long long *nb, t_format *fconf, t_fnum *fnum)
{
	if (fconf->opt == 'p'
		|| (ft_tolower(fconf->opt) == 'x' && fconf->flag & FLAG_HASH))
		fnum->prenum = ft_strdup("0x");
	else if (*nb < 0 && (fconf->opt == 'd' || fconf->opt == 'i'))
	{
		*nb = - (*nb);
		fnum->prenum = ft_strdup("-");
	}
	else if (fconf->flag & FLAG_PLUS)
		fnum->prenum = ft_strdup("+");
	else if (fconf->flag & FLAG_SPACE)
		fnum->prenum = ft_strdup(" ");
	if (fnum->prenum == NULL)
		fnum->prenum = ft_strdup("");
	if (fnum->prenum == NULL)
		return (ft_finalize_putnb(fnum, -1));
	fnum->len_prenum = ft_strlen(fnum->prenum);
	return (fnum->len_prenum);
}

static int	formated_number(long long nb, t_format *fconf, t_fnum *fnum)
{
	int	retval;

	fnum->nzeros = 0;
	fnum->nspaces = 0;
	retval = handle_zero_case(nb, fconf, fnum);
	if (retval != 0)
		return (retval);
	ft_prenum_handler(&nb, fconf, fnum);
	if (fconf->opt == 'p' || ft_tolower(fconf->opt) == 'x')
	{
		fnum->num = ft_ubasetoa(nb, 16);
		if (fnum->num == NULL)
			return (-1);
		if (fconf->opt == 'X')
		{
			ft_striter(fnum->prenum, ft_toupper);
			ft_striter(fnum->num, ft_toupper);
		}
	}
	else
		fnum->num = ft_ubasetoa(nb, 10);
	if (fnum->num == NULL)
		return (-1);
	fnum->len_num = (int) ft_strlen(fnum->num);
	return (0);
}

t_fnum	*ft_initialize_fnum(long long nb, t_format *fconf,
	t_fnum **fnum, int retval)
{
	*fnum = NULL;
	*fnum = malloc(sizeof(t_fnum));
	if (*fnum == NULL)
		return (NULL);
	(*fnum)->prenum = NULL;
	(*fnum)->num = NULL;
	(*fnum)->len_num = 0;
	(*fnum)->len_prenum = 0;
	retval = formated_number(nb, fconf, *fnum);
	if (retval < 0 && ft_finalize_putnb(*fnum, retval))
		return (NULL);
	if (fconf->prec + (*fnum)->len_prenum > (*fnum)->len_num)
		(*fnum)->nzeros = fconf->prec - (*fnum)->len_num;
	else if ((fconf->prec != -1 && ft_tolower(fconf->opt) == 'x')
		|| (fconf->prec >= 0
			&& fconf->prec < (*fnum)->len_prenum + (*fnum)->len_num))
		(*fnum)->nzeros = 0;
	else if ((fconf->flag & FLAG_ZERO) && fconf->width > 0)
		(*fnum)->nzeros = fconf->width - (*fnum)->len_prenum - (*fnum)->len_num;
	if (fconf->width > (*fnum)->len_num)
		(*fnum)->nspaces = fconf->width - (*fnum)->len_num - (*fnum)->nzeros
			- (*fnum)->len_prenum;
	return (*fnum);
}

static int	ft_finalize_putnb(t_fnum *fnum, int retval)
{
	if (fnum != NULL && fnum->num != NULL)
		free(fnum->num);
	if (fnum != NULL && fnum->prenum != NULL)
		free(fnum->prenum);
	if (retval < 0)
	{
		free(fnum);
		return (-1);
	}
	retval = fnum->len_num + fnum->nspaces * (fnum->nspaces > 0)
		+ fnum->nzeros * (fnum->nzeros > 0) + fnum->len_prenum;
	free(fnum);
	return (retval);
}

int	ft_itoa_formatted(long long nb, t_format *fconf, int fd, int retval)
{
	t_fnum	*fnum;

	if (fconf->opt == 'p' && nb == 0)
		return (ft_str_formatted("(nil)", fconf, fd));
	fnum = ft_initialize_fnum(nb, fconf, &fnum, 0);
	if (!(fconf->flag & FLAG_MINUS))
		retval = ft_putchars_n_fd(' ', fd, fnum->nspaces);
	if (retval < 0)
		return (ft_finalize_putnb(fnum, retval));
	retval = ft_putstr_fd(fnum->prenum, fd);
	if (retval < 0)
		return (ft_finalize_putnb(fnum, retval));
	if (((fconf->flag & FLAG_ZERO) && fconf->width > 0)
		|| (fconf->prec + fnum->len_prenum) > fnum->len_num)
		retval = ft_putchars_n_fd('0', fd, fnum->nzeros);
	if (retval < 0)
		return (ft_finalize_putnb(fnum, retval));
	retval = ft_putstr_fd(fnum->num, fd);
	if (retval < 0)
		return (ft_finalize_putnb(fnum, retval));
	if (fconf->flag & FLAG_MINUS)
		retval = ft_putchars_n_fd(' ', fd, fnum->nspaces);
	if (retval < 0)
		return (ft_finalize_putnb(fnum, retval));
	return (ft_finalize_putnb(fnum, retval));
}

/* '' (left-justified) < '0' (left zeros) < '-' (left spaces)*/
/* '' (no char for positive sign) < ' ' (space for positive sign) <
   '+' (plus * for positive sign) done */
/* '#' For 'x' and 'X' show '0x/X'. Always present in 'p' done */
/* precision: min number of digits */
/* width: min number of chars */
/* digits_number >= precision >= width */
