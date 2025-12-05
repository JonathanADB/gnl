#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(void)
{
    int fd;
    char *line;

    fd = open("archivo.txt", O_RDONLY);
    if (fd == -1)
    {
        perror("Error al abrir el archivo");
        return (1);
    }

    int i = 1;
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("Línea %d: %s", i, line);
        if (line[ft_strlen(line) - 1] != '\n')
            printf("\n"); // añadimos salto si no estaba
        free(line);
        i++;
    }


    close(fd);
    return (0);
}
