/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: epetrill <epetrill@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 10:58:32 by epetrill          #+#    #+#             */
/*   Updated: 2025/11/19 11:03:27 by epetrill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_putchar_mod(char c, int *count)
{
	write(1, &c, 1);
	(*count)++;
}

void	ft_putstr_mod(char *str, int *count)
{
	int	i;

	i = 0;
	if (!str)
	{
		ft_putstr_mod("(null)", count);
		return ;
	}
	while (str[i])
	{
		ft_putchar_mod(str[i], count);
		i++;
	}
}

void	ft_putnbr_hex(unsigned long nb, char *b, int *count, int f)
{
	if (f == 1 && nb == 0)
	{
		ft_putstr_mod("(nil)", count);
		return ;
	}
	f = 0;
	if (nb < ft_strlen(b))
		ft_putchar_mod(b[nb], count);
	else
	{
		ft_putnbr_hex(nb / ft_strlen(b), b, count, f);
		ft_putnbr_hex(nb % ft_strlen(b), b, count, f);
	}
}

void	ft_putnbr_dec(int nb, char *b, int *count)
{
	long	nbr;

	nbr = nb;
	if (nbr < 0)
	{
		ft_putchar_mod('-', count);
		nbr = -nbr;
	}
	if (nbr < (long)ft_strlen(b))
		ft_putchar_mod(b[nbr], count);
	else
	{
		ft_putnbr_dec(nbr / ft_strlen(b), b, count);
		ft_putnbr_dec(nbr % ft_strlen(b), b, count);
	}
}

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}
