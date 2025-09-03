/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/11 15:42:05 by emiro-co          #+#    #+#             */
/*   Updated: 2024/02/02 10:21:27 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strdup(const char *s)
{
	char	*k;

	if (!s)
		return (NULL);
	k = (char *)malloc(sizeof(char) * (ft_strlen(s) + 1));
	if (!k)
	{
		perror ("malloc");
		exit (1);
	}
	ft_strlcpy(k, (char *)s, ft_strlen(s) + 1);
	return (k);
}
