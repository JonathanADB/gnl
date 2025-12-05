#include "get_next_line.h"

static char *extract_line(char *s)
{
    int     len;
    char    *line;
    int     i;

    len = 0;
    while (s[len] && s[len] != '\n')
        len++;
    if (s[len] == '\n')
        len++; // incluir el salto de línea

    line = (char *)malloc(len + 1);
    if (!line)
        return (NULL);

    i = 0;
    while (i < len)
    {
        line[i] = s[i];
        i++;
    }
    line[len] = '\0';
    return (line);
}

static char *update_resto(char *s)
{
    char    *nl;

    nl = ft_strchr(s, '\n');
    if (!nl)
        return (NULL);
    return (ft_strdup(nl + 1));
}

char    *get_next_line(int fd)
{
    static char *resto;
    char        buffer[BUFFER_SIZE + 1];
    int         bytes_read;
    char        *line;
    char        *tmp;

    if (fd < 0 || BUFFER_SIZE <= 0)
        return (NULL);
    while (!resto || !ft_strchr(resto, '\n'))
    {
        bytes_read = read(fd, buffer, BUFFER_SIZE);
        if (bytes_read <= 0)
            break;
        buffer[bytes_read] = '\0';
        tmp = ft_strjoin(resto, buffer);
        free(resto);
        resto = tmp;
    }
    if (!resto || resto[0] == '\0')
        return (NULL);
    line = extract_line(resto);
    tmp = update_resto(resto);
    free(resto);
    resto = tmp;
    return (line);
}
