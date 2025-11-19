/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: epetrill <epetrill@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 15:07:52 by etienne.pet       #+#    #+#             */
/*   Updated: 2025/11/19 11:03:29 by epetrill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

const char	*ft_print_distr(const char *str, va_list vl, int *count)
{
	unsigned long	nb;

	if (*str == 'c')
		ft_putchar_mod((char)va_arg(vl, int), count);
	else if (*str == 's')
		ft_putstr_mod((char *)va_arg(vl, int *), count);
	else if (*str == 'i' || *str == 'd')
		ft_putnbr_dec((int)va_arg(vl, int), "0123456789", count);
	else if (*str == 'p')
	{
		nb = (unsigned long)va_arg(vl, void *);
		if (nb)
			ft_putstr_mod("0x", count);
		ft_putnbr_hex(nb, "0123456789abcdef", count, 1);
	}
	else if (*str == 'u')
		ft_putnbr_hex((unsigned)va_arg(vl, unsigned), "0123456789", count, 0);
	else
		ft_print_distr2(str, vl, count);
	return (str++);
}

void	ft_print_distr2(const char *str, va_list vl, int *count)
{
	if (*str == 'x')
		ft_putnbr_hex((unsigned)va_arg(vl, unsigned), "0123456789abcdef",
			count, 0);
	else if (*str == 'X')
		ft_putnbr_hex((unsigned)va_arg(vl, unsigned), "0123456789ABCDEF",
			count, 0);
	else if (*str == '%')
		ft_putchar_mod('%', count);
}

int	ft_printf(const char *str, ...)
{
	va_list	vl;
	int		count;

	va_start(vl, str);
	count = 0;
	while (*str)
	{
		if (*str != '%')
			ft_putchar_mod(*str, &count);
		else
			str = ft_print_distr(++str, vl, &count);
		str++;
	}
	va_end(vl);
	return (count);
}
