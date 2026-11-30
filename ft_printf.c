/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_prinft.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marisous <marisous@student.42lisb...>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 11:37:34 by marisous          #+#    #+#             */
/*   Updated: 2026/11/28 22:37:24 by marisous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include "libft/libft.h"
#include <stdio.h>
/* %[argument$][flags][width][.precision][length modifier]conversion */
/* "-+0# " for bonus flags */
/* (minimum) width.precision */
/* argument and length modifier are not required */

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	va_list	*p_ap;
	int		retval;
	char	*cur;

	retval = 0;
	cur = (char *) format;
	va_start(ap, format);
	p_ap = &ap;
	while (*cur != '\0')
	{
		if (*cur == '%' && *(cur + 1) == '%')
		{
			ft_putchar_fd('%', 1);
			cur++;
		}
		else if (*cur != '%')
			ft_putchar_fd(*cur, 1);
		else
			cur += ft_handle_vargs(cur, p_ap, &retval);
		cur++;
		retval++;
	}
	va_end(ap);
	return (retval);
}

/* #include "ft_printf.h" */
/* #include <limits.h> */
/* #include <stdio.h> */
/* #include <printf.h> */

/* int	main(void) */
/* { */
/* 	char	*str; */
/* 	char	*str2; */
/* 	int		aaaa; */
/* 	int		b; */

/* 	str = "test"; */
/* 	str2 = NULL; */
/* 	b = ft_printf("Test %% [%p] [%p] [%p] [%s] [%c]\n", */
/* 	(void*)ULONG_MAX, str, str2, str2,'0' +256); */
/* 	aaaa = printf("Test %% [%p] [%p] [%p] [%s] [%c]\n", */
/* 	(void*)ULONG_MAX, str, str2, str2,'0' +256); */

/*     ft_printf("char:    %c\n", 'A'); */
/*     ft_printf("string:  %s\n", "hello"); */
/*     ft_printf("pointer: %p\n", (void *)main); */
/*     ft_printf("int:     %d\n", -42); */
/*     ft_printf("uint:    %u\n", 3000000000u); */
/*     ft_printf("hex lc:  %x\n", 255); */
/*     ft_printf("hex uc:  %X\n", 255); */
/*     ft_printf("percent: %%\n"); */

/*     ft_printf("%d %d\n", b, aaaa); */
/* 	return (0); */
/* } */
