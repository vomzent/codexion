/* ************************************************************************** */
/*                                                                            */
/*                                                                            */
/*   utils.c                                                                  */
/*                                                                            */
/*   By: vcoevert <vcoevert@student.codam.nl>                                 */
/*                                                                            */
/*   Created: 2026/11/04 11:35:09 by vcoevert                           404   */
/*   Updated: 2026/11/04 13:49:56 by vcoevert            asciiart not found   */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
// from stdlib import malloc, size_t, __SIZE_MAX__

void	*ft_malloc(size_t nmemb, size_t size)
{
	if (!nmemb || !size)
		return (0);
	if (nmemb > __SIZE_MAX__ / size)
		return (0);
	return(malloc(nmemb * size));
}
