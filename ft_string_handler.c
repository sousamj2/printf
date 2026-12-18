/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_string_handler.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marisous <marisous@student.42lisb...>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 16:47:54 by marisous          #+#    #+#             */
/*   Updated: 2026/12/18 23:33:24 by marisous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include "libft.h"

/**
 * @brief Writes at most @p n bytes of a string to a file descriptor.
 *
 * Iterates over @p s character by character, calling @c ft_putchar_fd() for
 * each one, and stops as soon as the null terminator is reached or @p n
 * characters have been written, whichever comes first.
 *
 * @param s  Pointer to the string to write (need not be null-terminated if
 *           @p n is within the allocated region).
 * @param fd The file descriptor to write to.
 * @param n  Maximum number of characters to write.
 */
static int	ft_putstr_fd_n(const char *s, int fd, int n);

static int	ft_null_str_handler(char *s, t_format *fconf, int fd);

int	ft_char_formatted(t_format *fconf, int c, int fd)
{
	int	retval;

	retval = 0;
	if (!(fconf->flag & FLAG_MINUS) && fconf->opt != '%')
		retval = ft_putchars_n_fd(' ', fd, fconf->width - 1);
	if (retval < 0)
		return (-1);
	retval = ft_putchar_fd(c, fd);
	if (retval < 0)
		return (-1);
	if ((fconf->flag & FLAG_MINUS) && fconf->opt != '%')
		retval = ft_putchars_n_fd(' ', fd, fconf->width -1);
	if (retval < 0)
		return (-1);
	return (1 + (fconf->width -1) * (fconf->width >= 0));
}

int	ft_null_str_handler(char *s, t_format *fconf, int fd)
{
	s = "(null)";
	if (fconf->prec >= 0 && fconf->prec < (int) ft_strlen(s))
		s = "";
	return (ft_str_formatted(s, fconf, fd));
}

int	ft_str_formatted(char *s, t_format *fconf, int fd)
{
	int	nspaces;
	int	len;
	int	retval;

	retval = 0;
	if (s == NULL)
		return (ft_null_str_handler(s, fconf, fd));
	len = (int) ft_strlen(s);
	if (0 <= fconf->prec && fconf->prec < len)
		len = fconf->prec;
	nspaces = fconf->width - len;
	if (nspaces < 0)
		nspaces = 0;
	if (!(fconf->flag & FLAG_MINUS))
		retval = ft_putchars_n_fd(' ', fd, nspaces);
	if (retval < 0)
		return (-1);
	retval = ft_putstr_fd_n(s, fd, len);
	if (retval < 0)
		return (-1);
	if (fconf->flag & FLAG_MINUS)
		retval = ft_putchars_n_fd(' ', fd, nspaces);
	if (retval < 0)
		return (-1);
	return (len + nspaces);
}

static int	ft_putstr_fd_n(const char *s, int fd, int n)
{
	int	index;
	int	retval;

	index = 0;
	while (*s != '\0' && index < n)
	{
		retval = ft_putchar_fd(*s, fd);
		if (retval < 0)
			return (-1);
		s++;
		index++;
	}
	return (0);
}

int	ft_putchars_n_fd(const char c, int fd, int n)
{
	int	index;

	index = 0;
	while (index < n)
	{
		if (ft_putchar_fd(c, fd) < 0)
			return (-1);
		index++;
	}
	return (0);
}
