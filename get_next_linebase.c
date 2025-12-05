#include "get_next_line.h"

char *get_next_line(int fd)
{
    char *buffer;
    int bytes_read;
    int i = 0;

    // Reservamos memoria para el buffer
    buffer = malloc(1024); // tamaño fijo por ahora
    if (!buffer) // esta comprobación es importante para evitar errores de memoria
        return NULL;

    // Leemos del archivo
    bytes_read = read(fd, buffer, 1023); // dejamos espacio para '\0'
    if (bytes_read <= 0)
    {
        free(buffer);
        return NULL;
    }

    // Buscamos el salto de línea
    while (i < bytes_read && buffer[i] != '\n')
        i++;

    // Si encontramos '\n', cortamos ahí
    if (i < bytes_read)
        buffer[i + 1] = '\0';
    else
        buffer[bytes_read] = '\0';

    return buffer;
}