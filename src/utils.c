/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   utils.c                                                                  */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/04 11:35:09 by vcoevert                           404   */
/*   Updated: 2026/11/24 18:22:07 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
// from stdlib import malloc, size_t, __SIZE_MAX__

void	*cdx_malloc(size_t nmemb, size_t size)
{
	if (!nmemb || !size)
		return (0);
	if (nmemb > __SIZE_MAX__ / size)
		return (0);
	return (malloc(nmemb * size));
}

static char	*itoa_alloc_mem(int n, int *size, int *sign)
{
	int		i;
	char	*str;

	*size = 1;
	*sign = 0;
	i = n;
	while (i / 10 != 0)
	{
		*size += 1;
		i /= 10;
	}
	if (n < 0)
		*sign += 1;
	str = malloc((*size + *sign + 1) * sizeof(char));
	if (!str)
		return (0);
	return (str);
}

char	*cdx_itoa(int n)
{
	int		i;
	int		size;
	char	*str;
	int		sign;
	int		d;

	str = itoa_alloc_mem(n, &size, &sign);
	if (!str)
		return (0);
	str[size-- + sign] = '\0';
	if (sign)
		str[0] = '-';
	i = n;
	while (size >= 0)
	{
		d = i % 10;
		if (sign)
			d *= -1;
		str[size + sign] = d + '0';
		i /= 10;
		size--;
	}
	return (str);
}

void	*cdx_memset(void *s, int c, size_t n)
{
	unsigned char	*ptr;
	size_t			i;

	i = 0;
	ptr = s;
	while (i < n)
	{
		ptr[i] = (unsigned char)c;
		i++;
	}
	return (s);
}
