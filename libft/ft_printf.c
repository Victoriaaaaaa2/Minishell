/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 14:33:44 by zhwu              #+#    #+#             */
/*   Updated: 2025/08/05 21:03:13 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
/*
t_format	format_init(void)
{
	t_format	f;

	f.left_justify = 0;
	f.zero_padding = 0;
	f.width = 0;
	f.precision = 0;
	f.precision_set = 0;
	f.plus_sign = 0;
	f.space_sign = 0;
	f.alt_form = 0;
	return (f);
}*/

int	ft_atoi_and_advance(const char **format)
{
	int	result;

	result = 0;
	while (**format >= '0' && **format <= '9')
	{
		result = result * 10 + (**format - '0');
		(*format)++;
	}
	return (result);
}

const char	*parse_flags(const char *format, t_format *f)
{
	while (*format == '-' || *format == '0'
		|| *format == '+' || *format == ' ' || *format == '#')
	{
		if (*format == '-')
			f->left_justify = 1;
		if (*format == '0')
			f->zero_padding = 1;
		if (*format == '+')
			f->plus_sign = 1;
		if (*format == ' ')
			f->space_sign = 1;
		if (*format == '#')
			f->alt_form = 1;
		format++;
	}
	if (*format > '0' && *format <= '9')
		f->width = ft_atoi_and_advance(&format);
	if (*format == '.')
	{
		f->precision_set = 1;
		format++;
		f->precision = ft_atoi_and_advance(&format);
	}
	return (format);
}

int	dispatch_format(char c, t_format f, va_list *arg)
{
	if (c == 'c')
		return (print_char(va_arg(*arg, int), f));
	else if (c == 's')
		return (print_str(va_arg(*arg, char *), f));
	else if (c == 'd' || c == 'i')
		return (print_int(va_arg(*arg, int), f));
	else if (c == 'u')
		return (print_uint(va_arg(*arg, unsigned int), f));
	else if (c == 'x')
		return (print_hex(va_arg(*arg, unsigned int), 0, f));
	else if (c == 'X')
		return (print_hex(va_arg(*arg, unsigned int), 1, f));
	else if (c == 'p')
		return (print_ptr(va_arg(*arg, void *), f));
	else if (c == '%')
		return (ft_putchar('%'), 1);
	return (0);
}

int	ft_printf(const char *format, ...)
{
	va_list		arg;
	int			done;
	t_format	f;

	if (!format)
		return (-1);
	done = 0;
	va_start(arg, format);
	while (*format)
	{
		if (*format == '%' && *(format + 1))
		{
			ft_bzero(&f, sizeof(t_format));
			format++;
			format = parse_flags(format, &f);
			done += dispatch_format(*format++, f, &arg);
		}
		else
			done += write(1, format++, 1);
	}
	va_end(arg);
	return (done);
}
