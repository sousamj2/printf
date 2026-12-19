/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marisous <marisous@student.42lisb...>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 11:37:44 by marisous          #+#    #+#             */
/*   Updated: 2026/12/19 17:06:33 by marisous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <limits.h>
# include "libft.h"

/**
 * @brief Bitmask flags for printf conversion specifiers.
 *
 * Each enumerator represents one flag character recognised in a format
 * string and is stored as a single bit so that multiple flags can be
 * combined with bitwise OR in a single @c int field.
 *
 * @var FLAG_MINUS  @c '-' — left-justify the output within the field width.
 * @var FLAG_ZERO   @c '0' — pad the field with leading zeros instead of spaces.
 * @var FLAG_HASH   @c '#' — prefix octal with @c 0, hex with @c 0x / @c 0X.
 * @var FLAG_SPACE  @c ' ' — prefix a positive number with a space.
 * @var FLAG_PLUS   @c '+' — always show the sign (@c + or @c -) for numbers.
 */
enum e_flags
{
	FLAG_MINUS = 1u << 0,
	FLAG_ZERO = 1u << 1,
	FLAG_HASH = 1u << 2,
	FLAG_SPACE = 1u << 3,
	FLAG_PLUS = 1u << 4
};

/**
 * @brief Parsed representation of a single printf format specifier.
 *
 * Filled in by ft_next_conv() after scanning the substring that follows
 * a @c % character.  Every field has an explicit "not set" sentinel so
 * that callers can distinguish an absent modifier from a zero value.
 *
 * @var t_format::prec   Precision value (@c -1 when no precision was given).
 * @var t_format::width  Minimum field width (@c -1 when not specified).
 * @var t_format::flag   Bitwise OR of zero or more @c e_flags values.
 * @var t_format::opt    The conversion specifier character
 *                       (@c c, @c s, @c p, @c d, @c i, @c u, @c x, @c X,
 *                       or @c %).
 */
typedef struct s_format
{
	int		prec;
	int		width;
	int		flag;
	char	opt;
}	t_format;

/**
 * @brief Intermediate buffer used while rendering a formatted number.
 *
 * Populated by formated_number(), handle_zero_case(), and
 * ft_prenum_handler() before the final output is written to the file
 * descriptor.
 *
 * @var t_fnum::prenum      Heap-allocated prefix string (@c "-", @c "+",
 *                          @c " ", @c "0x", @c "0X", or @c "").
 * @var t_fnum::num         Heap-allocated string of the absolute numeric
 *                          digits (base-10 or base-16).
 * @var t_fnum::nzeros      Number of leading zeros required by the precision.
 * @var t_fnum::nspaces     Number of padding spaces required by the width.
 * @var t_fnum::len_num     Cached @c ft_strlen of @c num.
 * @var t_fnum::len_prenum  Cached @c ft_strlen of @c prenum.
 */
typedef struct s_fnum
{
	char	*prenum;
	char	*num;
	int		nzeros;
	int		nspaces;
	int		len_num;
	int		len_prenum;
}	t_fnum;

/**
 * @brief Converts an unsigned integer to a heap-allocated string in any base.
 *
 * Converts @p n (treated as unsigned) to its textual representation in
 * the given base.  The returned pointer is the start of the allocation and
 * can be passed directly to @c free().
 *
 * @param n      The unsigned value to convert.
 * @param n_base The numeric base (e.g. @c 10 for decimal, @c 16 for hex).
 * @return Pointer to a null-terminated, heap-allocated string, or @c NULL
 *         if the allocation fails.
 */
char	*ft_ubasetoa(unsigned long long n, int n_base);

/**
 * @brief Applies a character-mapping function to every byte of a string.
 *
 * Iterates over @p s in place, replacing each character with the return
 * value of @p f (cast to @c char).  Each character is passed to @p f as
 * @c unsigned char to avoid undefined behaviour with standard @c ctype
 * functions.
 *
 * @param s Pointer to the null-terminated string to transform (modified
 *          in place).
 * @param f Pointer to a function that maps one character to another
 *          (e.g. @c ft_toupper, @c ft_tolower).
 */
void	ft_striter(char *s, int (*f)(int));

/**
 * @brief Writes a character to a file descriptor @p n times.
 *
 * Uses @c ft_putchar_fd() internally for each repetition.  Writes nothing
 * when @p n is zero or negative.
 *
 * @param c  The character to repeat.
 * @param fd The file descriptor to write to.
 * @param n  Number of times to write @p c.
 */
int		ft_putchars_n_fd(const char c, int fd, int n);

/**
 * @brief Writes a formatted integer (or pointer) to a file descriptor.
 *
 * Applies precision (minimum digits), field width, left/right justification,
 * zero-padding, prefix, and sign rules as described by @p fconf, writing
 * all output to @p fd.  Special case: a null pointer (@c 'p' with value
 * @c 0) delegates to ft_str_formatted() with @c "(nil)" so width and
 * alignment flags still apply.  Heap buffers allocated during formatting
 * are freed before returning.
 *
 * @param nb    The value to format.  For @c 'p' the caller casts to
 *              @c unsigned @c long @c long, and for @c 'u'/@c 'x'/@c 'X'
 *              passes @c unsigned @c int (converted to @c long @c long).
 * @param fconf Pointer to the parsed format specifier (precision, width,
 *              flags, and conversion option).
 * @param fd    The file descriptor to write the formatted output to.
 * @return Total number of characters written to @p fd.
 */
int		ft_itoa_formatted(long long nb, t_format *fconf, int fd, int retval);

/**
 * @brief Writes a single formatted string argument to a file descriptor.
 *
 * Applies precision (maximum characters printed) and field width with
 * left/right justification, writing the result to @p fd.  A @c NULL
 * pointer is treated as @c "(null)", or as @c "" when an explicit
 * precision smaller than the length of @c "(null)" is given.
 *
 * @param s     The string to print (may be @c NULL).
 * @param fconf Pointer to the parsed format specifier (precision, width,
 *              flags).
 * @param fd    The file descriptor to write the formatted string to.
 * @return Total number of characters written to @p fd.
 */
int		ft_str_formatted(char *s, t_format *fconf, int fd);

/**
 * @brief Writes a single formatted character argument to a file descriptor.
 *
 * Outputs @p c via @c ft_putchar_fd() to file descriptor @p fd.  When
 * @c fconf->opt is not @c '%', applies @c fconf->width space padding before
 * or after @p c according to @c FLAG_MINUS.
 *
 * @param fconf Pointer to the parsed format specifier (width, flags, and
 *              conversion option).
 * @param c     The character value obtained from the variadic argument list
 *              (or @c '%' for a literal percent conversion).
 * @param fd    The file descriptor to write the character to.
 * @return Total number of characters written to @p fd.
 */
int		ft_char_formatted(t_format *fconf, int c, int fd);

/**
 * @brief Dispatches a single @c % conversion to the appropriate formatter.
 *
 * Called by ft_printf() whenever a @c % is encountered (including @c %%).
 * Initialises a @c t_format, calls @c ft_next_conv() to parse the specifier,
 * then dispatches to ft_char_formatted(), ft_str_formatted(), or
 * ft_itoa_formatted(), forwarding @p fd to the selected formatter.  The
 * return value of each formatter minus one is added to @p *retval (the
 * caller increments by one for the character that opened the specifier).
 *
 * @param format Pointer to the @c % character in the original format string.
 * @param ap     Pointer to the variadic argument list maintained by
 *               ft_printf().
 * @param retval Pointer to the running character count; updated in place.
 * @param fd     The file descriptor to write the formatted conversion to.
 * @return Offset from @p format to the conversion specifier character, so
 *         the caller can advance its cursor past the whole specifier.
 */
int		ft_handle_vargs(char *format, va_list *ap, int *retval, int fd);

/**
 * @brief Handles zero-value formatting edge cases for numeric conversions.
 *
 * When @p nb is @c 0 and precision is explicitly @c 0, produces empty @c num
 * and @c prenum strings and sets @c nspaces to @c fconf->width.  When @p nb
 * is @c 0 for @c 'x' or @c 'X' with @c FLAG_HASH, suppresses the @c "0x"/@c "0X"
 * prefix, emits @c "0", and adjusts @c nspaces for @c fconf->width.
 *
 * @param nb    The numeric value being formatted.
 * @param fconf Pointer to the parsed format specifier.
 * @param fnum  Pointer to the t_fnum structure populated on a match.
 * @return @c 1 if a zero special case was handled, @c 0 otherwise.
 */
int		handle_zero_case(long long nb, t_format *fconf, t_fnum *fnum);

/**
 * @brief Minimal re-implementation of the standard printf(3) function.
 *
 * Iterates over @p format one character at a time:
 * - Literal characters are written directly to stdout (@c fd = @c 1).
 * - Any @c % sequence (including @c %%) is handled by ft_handle_vargs()
 *   with @c fd = @c 1, which parses the full specifier, consumes any
 *   matching variadic argument, and writes the formatted result to stdout.
 *
 * Supported conversion specifiers: @c c, @c s, @c p, @c d, @c i,
 * @c u, @c x, @c X, @c %.
 *
 * Supported flags (bonus): @c -, @c 0, @c #, @c +, @c ' ' (space).
 *
 * @param format Null-terminated format string following the
 *               @c %[flags][width][.precision]specifier grammar of
 *               the standard printf(3).
 * @param ...    Variadic arguments matching the conversion specifiers in
 *               @p format.
 * @return Total number of characters written to stdout.
 */
int		ft_printf(const char *format, ...);
#endif
