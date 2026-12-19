/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_variadic_handler.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marisous <marisous@student.42lisb...>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 16:51:31 by marisous          #+#    #+#             */
/*   Updated: 2026/12/19 16:58:27 by marisous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include "libft.h"

/**
 * @brief Scans a format string past @c % to find and parse one conversion.
 *
 * Advances @p c past flag characters (@c -, @c 0, @c #, @c +, @c space),
 * an optional field-width digit sequence (via ft_handle_cursor_width()
 * when @c fconf->prec < @c 0), an optional @c .precision value, and finally
 * the conversion specifier character (@c c, @c s, @c p, @c d, @c i, @c u,
 * @c x, @c X, or @c %).  All parsed modifiers are written into @p fconf.
 * The @c '0' flag is only recognised before @c '.' (@c fconf->prec < @c 0).
 *
 * @param c     Pointer into the format string; on entry points at the
 *              opening @c % character.
 * @param fconf Pointer to a @c t_format structure to fill in; must be
 *              initialised with @c prec = @c width = @c -1 and @c flag = @c 0
 *              by the caller before the call.
 * @return Pointer to the conversion specifier character inside the format
 *         string, or @c NULL if the end of string is reached without
 *         finding a recognised specifier.
 */
static char		*ft_next_conv(char *c, t_format *fconf);

/**
 * @brief Parses a field-width integer and computes the cursor advance offset.
 *
 * Converts the decimal digits starting at @p c with @c ft_atoi(), stores the
 * result in @c fconf->width, and measures its digit count via ft_ubasetoa()
 * so the caller's scan loop skips past the remaining width digits.
 *
 * @param c     Pointer to the first digit of the field width.
 * @param fconf Pointer to the @c t_format structure whose @c width field is
 *              updated.
 * @return Number of additional characters to advance @p c (digit count - 1).
 */
static size_t	ft_handle_cursor_width(char *c, t_format *fconf);

t_format		*ft_init_fconf(char *cur, char **next);

t_format	*ft_init_fconf(char *cur, char **next)
{
	t_format	*ptr_fc;

	ptr_fc = malloc(sizeof(t_format));
	if (ptr_fc == NULL || cur == NULL)
		return (NULL);
	ptr_fc->prec = -1;
	ptr_fc->width = -1;
	ptr_fc->flag = 0;
	ptr_fc->opt = '\0';
	*next = (char *)ft_next_conv(cur, ptr_fc);
	ptr_fc->opt = **next;
	return (ptr_fc);
}

int	ft_handle_vargs(char *cur, va_list *ap, int *retval, int fd)
{
	char		*next;
	t_format	*ptr_fc;
	int			check;

	ptr_fc = ft_init_fconf(cur, &next);
	if (ptr_fc == NULL)
		return (-1);
	check = 0;
	if (ptr_fc->opt == 'c')
		check = ft_char_formatted(ptr_fc, va_arg(*ap, int), fd);
	else if (ptr_fc->opt == '%')
		check = ft_char_formatted(ptr_fc, '%', fd);
	else if (ptr_fc->opt == 's')
		check = ft_str_formatted(va_arg(*ap, char *), ptr_fc, fd);
	else if (ptr_fc->opt == 'p')
		check = ft_itoa_formatted((unsigned long long)va_arg(*ap, void *),
				ptr_fc, fd, 0);
	else if (ft_tolower(ptr_fc->opt) == 'x' || ptr_fc->opt == 'u')
		check = ft_itoa_formatted(va_arg(*ap, unsigned int), ptr_fc, fd, 0);
	else
		check = ft_itoa_formatted(va_arg(*ap, int), ptr_fc, fd, 0);
	if (check < 0)
		return (free(ptr_fc), -1);
	*retval += check - 1;
	return (free(ptr_fc), next - cur);
}

static size_t	ft_handle_cursor_width(char *c, t_format *fconf)
{
	char	*width;
	size_t	retval;

	fconf->width = ft_atoi(c);
	width = ft_ubasetoa(fconf->width, 10);
	retval = ft_strlen(width) - 1;
	free(width);
	return (retval);
}

static char	*ft_next_conv(char *c, t_format *fconf)
{
	while (*c != '\0')
	{
		c++;
		if (*c == 'c' || *c == 's' || *c == 'p' || *c == 'd' || *c == 'i'
			|| *c == 'u' || *c == 'x' || *c == 'X' || *c == '%')
			return (c);
		else if (*c == '.')
			fconf->prec = ft_atoi(c + 1);
		else if (*c >= '1' && *c <= '9' && fconf->prec < 0)
			c += ft_handle_cursor_width(c, fconf);
		else if (*c == '#')
			fconf->flag |= FLAG_HASH;
		else if (*c == '0' && fconf->prec < 0)
			fconf->flag |= FLAG_ZERO;
		else if (*c == '-')
			fconf->flag |= FLAG_MINUS;
		else if (*c == ' ')
			fconf->flag |= FLAG_SPACE;
		else if (*c == '+')
			fconf->flag |= FLAG_PLUS;
	}
	return (NULL);
}
