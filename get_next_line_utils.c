/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malquran <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 04:16:26 by malquran          #+#    #+#             */
/*   Updated: 2026/12/04 21:14:00 by malquran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

size_t ft_strlen(const char *str)
{
    size_t i;

    i = 0;
    if (str == NULL) // str is the addreas // str[i] is el 7arf bhad el addreas
    {
        return (0);
    }
    while (str[i])
    {
        i++;
    }
    return (i);
}

char    *ft_strchr(char *s, int c)
{
    int i;

    i = 0;
    if (s == NULL)
    {
        return (NULL);
    }
    while (s[i])
    {
        if (s[i] == c)
        {
            return (&s[i]);
        }
        i++;
    }
    if (c == '\0')
    {
        return (&s[i]);
    }
    return (NULL);
}

char	*ft_strjoin(char *s1, char *s2)
{
	int		i;
	int		j;
	size_t	size;
	char	*new;

	size = ft_strlen(s1) + ft_strlen(s2) + 1;
	new = malloc(size);
	i = 0;
	j = 0;
	if (new == NULL)
		return (NULL);
	while (s1 != NULL && s1[i])
	{
		new[i] = s1[i];
		i++;
	}
	free(s1);
	while (s2[j])
	{
		new[i] = s2[j];
		i++;
		j++;
	}
	new[i] = '\0';
	return (new);
}

char	*ft_substr(char *s, size_t start, size_t len)
{
	size_t	i;
	char	*new;
	size_t	real;

	i = 0;
	if (s == NULL)
		return (NULL);
	real = ft_strlen(s) - start;
	if (len < real)
		real = len;
	new = malloc(real + 1);
	if (new == NULL)
		return (NULL);
	while (i < real)
	{
		new[i] = s[start + i];
		i++;
	}
	new[i] = '\0';
	return (new);
}
// ارجع راجعو كامل لازم ترجع تراجعو في اشياء مش فاهمها زي هاض فنكشن ليش 
// اخر فنكشننننننننننن لازممممممممممم ترجع تدرسو لازمممممممممممممم

// ارجع ادرس المالوك والفري
// خصوصا اخر اثنين فنكشن