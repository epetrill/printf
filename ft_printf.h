/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: epetrill <epetrill@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 11:00:15 by epetrill          #+#    #+#             */
/*   Updated: 2025/11/19 10:56:25 by epetrill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <unistd.h>
# include <stdarg.h>

typedef struct s_info
{
	int	count;
}				t_info;

size_t		ft_strlen(const char *str);
void		ft_putchar_mod(char c, int *count);
void		ft_putstr_mod(char *str, int *count);
void		ft_putnbr_hex(unsigned long nb, char *b, int *count, int f);
void		ft_putnbr_dec(int nb, char *b, int *count);
const char	*ft_print_distr(const char *str, va_list vl, int *count);
int			ft_printf(const char *str, ...);
void		ft_print_distr2(const char *str, va_list vl, int *count);

#endif