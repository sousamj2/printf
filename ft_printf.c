/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_prinft.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marisous <marisous@student.42lisb...>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 11:37:34 by marisous          #+#    #+#             */
/*   Updated: 2026/12/18 21:04:09 by marisous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "ft_printf.h"
#include <limits.h>
#include <stdio.h>
#include <printf.h>

size_t get_mem_curr();
void __wrap_free(void *ptr);
void *__wrap_malloc(size_t size);

#include "ft_printf.h"
#include "libft.h"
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
	int		check;

	retval = 0;
	cur = (char *) format;
	va_start(ap, format);
	p_ap = &ap;
	while (*cur != '\0')
	{
		if (*cur != '%')
			check = ft_putchar_fd(*cur, 1);
		else
		{
			check = ft_handle_vargs(cur, p_ap, &retval, 1);
			cur += check;
		}
		if (check < 0)
			return (-1);
		cur++;
		retval++;
	}
	va_end(ap);
	return (retval);
}

/* int	amain(void) */
/* { */
/* 	char	*str; */
/* 	char	*str2; */
/* 	int		aaaa; */
/* 	int		b = 0; */
/* 	str = "test"; */
/* 	str2 = NULL; */
/* 	b = ft_printf("%X %XX %X\n\n", 1u, 2u, 4294967293u); */
/* 	/\* b = ft_printf("%p %p %p\n", (void *)str, (void *)0, (void *)(str + 700)); */
/* 	 *\/ */

/* 	/\* printf("-------------------%ld\n", get_mem_curr()); *\/ */
/* /\* 	b = ft_printf("Test [%8.0i] [%p] [%p] [%-9.1s] [%c]\r", *\/ */
/* /\* 0, str, str2, str2,'0' +256); *\/ */
/* 	aaaa = printf("Test [%8.0i] [%p] [%p] [%-9.1s] [%c]", */
/* 0, str, str2, str2,'0' +256); */
/*     /\* b = ft_printf("char:    [%-2c]\n", 'A'); *\/ */
/*     /\* aaaa = printf("char:    [%-2c]\n", 'A'); *\/ */
/*     /\* b = ft_printf("int:    [%01d]\n", 10000); *\/ */
/* 	/\* aaaa = printf("int:    [%01d]\n", 10000); *\/ */
/*     /\* b = ft_printf("hash:    [%#3x]\n", 0); *\/ */
/* 	/\* aaaa = printf("hash:    [%#3x]\n", 0); *\/ */
/*     /\* ft_printf("string:  %s\n", "hello"); *\/ */
/*     /\* b = ft_printf("pointer: [%5.0i]\n", 0); *\/ */
/*     /\* aaaa = printf("pointer: [%5.0i]\n", 0); *\/ */
/*     /\* ft_printf("pointer: %p\n", (void *)main); *\/ */
/*     /\* printf("NULL pointer: [%-10.8s]\n", str2); *\/ */
/*     /\* ft_printf("NULL pointer: [%-10.8s]\n", str2); *\/ */
/*     /\* ft_printf("int:     %d\n", -42); *\/ */
/*     /\* ft_printf("uint:    [%5.0i]\n", 0); *\/ */
/*     /\* printf("uint:    [%5.0i]\n", 0); *\/ */
/*     /\* printf   ("hex lc:  [%0110.8x]\n", 2705171059u); *\/ */
/*     /\* ft_printf("hex lc:  [%0110.8x]\n", 2705171059u); *\/ */
/*     /\* printf   ("hex lc:  [%03x]\n", 43); *\/ */
/*     /\* ft_printf("hex lc:  [%03x]\n", 43); *\/ */
/*     /\* ft_printf("hex uc:  %X\n", 255); *\/ */
/*     /\* ft_printf("percent: [%05%]\n"); *\/ */
/* 	/\* printf   ("percent: [%05%]\n"); *\/ */
/* 	b = ft_printf("value=%d/%i hex=%x/%X unsigned=%u text=%s char=%c %%\n\n", */
/* 				  -1735137375, 1735137374, 2897500191u, 2897500191u, 2897500191u,"edge%case", 8); */
/* 	aaaa = printf("value=%d/%i hex=%x/%X unsigned=%u text=%s char=%c %%\n\n", */
/* 				  -1735137375, 1735137374, 2897500191u, 2897500191u, 2897500191u,"edge%case", 8); */

	
/*     ft_printf("%d %d\n", b, aaaa); */
/* 	return (0); */
/* } */
