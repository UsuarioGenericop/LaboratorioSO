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
        fprintf(stderr, "Error en los argumentos\n");
        exit(-1);
    }

    if (num_linies <= 0)
    {
        fprintf(stderr, "Error: el número de líneas debe ser positivo\n");
        exit(-1);
    }

    int fd = open(nom_fitxer, O_RDONLY);
    if (fd == -1)
    {
        perror("Error al abrir el archivo");
        exit(-1);
    }

    off_t tam = lseek(fd, 0, SEEK_END);
    if (tam == (off_t)-1)
    {
        perror("Error en lseek al final del archivo");
        close(fd);
        exit(-1);
    }

    off_t posicion_inicio = 0;

    if (tam > 0)
    {
        off_t posicion = tam - 1;
        char c;
        ssize_t bytes_llegits;
        int saltos = 0;

        if (lseek(fd, posicion, SEEK_SET) == (off_t)-1 ||
            (bytes_llegits = read(fd, &c, 1)) == -1)
        {
            perror("Error al leer el último byte");
            close(fd);
            exit(-1);
        }

        if (bytes_llegits == 1 && c == '\n')
        {
            if (posicion == 0)
            {
                posicion_inicio = 0;
            }
            else
            {
                posicion--;
            }
        }

        if (!(bytes_llegits == 1 && c == '\n' && tam == 1))
        {
            while (1)
            {
                if (lseek(fd, posicion, SEEK_SET) == (off_t)-1 ||
                    (bytes_llegits = read(fd, &c, 1)) == -1)
                {
                    perror("Error al retroceder por el archivo");
                    close(fd);
                    exit(-1);
                }

                if (bytes_llegits == 1 && c == '\n')
                {
                    saltos++;
                    if (saltos == num_linies)
                    {
                        posicion_inicio = posicion + 1;
                        break;
                    }
                }

                if (posicion == 0)
                {
                    posicion_inicio = 0;
                    break;
                }

                posicion--;
            }
        }
    }

    if (lseek(fd, posicion_inicio, SEEK_SET) == (off_t)-1)
    {
        perror("Error al posicionarse en el inicio de las líneas");
        close(fd);
        exit(-1);
    }

    char c;
    ssize_t bytes_llegits;
    while ((bytes_llegits = read(fd, &c, 1)) == 1)
    {
        if (write(1, &c, 1) == -1)
        {
            perror("Error al escribir en la salida estándar");
            close(fd);
            exit(-1);
        }
    }

    if (bytes_llegits == -1)
    {
        perror("Error al leer el archivo");
        close(fd);
        exit(-1);
    }

    if (close(fd) == -1)
    {
        perror("Error al cerrar el archivo");
        exit(-1);
    }

    return 0;
}