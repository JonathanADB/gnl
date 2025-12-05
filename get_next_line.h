#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>  // malloc, free
# include <unistd.h>  // read

// Si no se define BUFFER_SIZE al compilar, damos un valor por defecto
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 32
# endif

// Prototipo principal
char    *get_next_line(int fd);

// Prototipos de funciones auxiliares
size_t  ft_strlen(const char *s);
size_t  ft_strlcpy(char *dst, const char *src, size_t size);
char    *ft_strdup(const char *s);
char    *ft_strchr(const char *s, int c);
char    *ft_strjoin(char const *s1, char const *s2);

#endif
