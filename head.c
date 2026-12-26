
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define LINEAS_DEFAULT 10
int main(int argc, char *argv[])
{
    int num_linies = LINEAS_DEFAULT;
    const char *nom_fitxer;
    if (argc == 2)
    {
        nom_fitxer = argv[1];
    }
    else if (argc == 4 && strcmp(argv[1], "-n") == 0)
    {
        num_linies = atoi(argv[2]);
        nom_fitxer = argv[3];
    }
    else
    {
        fprintf(stderr, "Error dels arguments\n");
        exit(-1);
    }
    if (num_linies <= 0)
    {
        fprintf(stderr, "Error: el nombre de linies ha de ser positiu\n");
        exit(-1);
    }
    int fd = open(nom_fitxer, O_RDONLY);
    if (fd == -1)
    {
        perror("Error al obrir el fitxer");
        exit(-1);
    }
    char c;
    int escrites = 0;
    ssize_t bytes_llegits;
    while (escrites < num_linies && (bytes_llegits = read(fd, &c, 1)) == 1)
    {
        if (write(1, &c, 1) == -1)
        {
            perror("Error en escriure a la sortida estandard");
            close(fd);
            exit(-1);
        }
        if (c == '\n')
        {
            escrites++;
        }
    }
    if (bytes_llegits == -1)
    {
        perror("Error en llegir el fitxer");
        close(fd);
        exit(-1);
    }
    if (close(fd) == -1)
    {
        perror("Error al tancar el fitxer");
        exit(-1);
    }
    return 0;
}
