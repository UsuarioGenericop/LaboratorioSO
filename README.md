# LaboratorioSO

This repository contains two small C programs that reproduce the basic behavior
of the Unix `head` and `tail` commands. They were developed for a systems
programming lab about low-level file input/output and operating-system system
calls.

The programs use file descriptors and the `open`, `read`, `write`, `lseek`, and
`close` functions rather than buffered file I/O such as `fopen` or `fgets`.
File contents are written to standard output (file descriptor `1`); diagnostic
messages are written to standard error.

## Files

- `head.c` — implementation of `my_head`, which prints the first lines of a
  file.
- `tail.c` — implementation of `my_tail`, which prints the last lines of a
  file.
- `ca-net.csv` — sample input file used by the tests.
- `test.sh` — compares the programs' output with the system `head` and `tail`
  commands and checks invalid-argument cases.

## Build

Compile each program from the repository directory with GCC:

```sh
gcc -Wall -Wextra -pedantic -o my_head head.c
gcc -Wall -Wextra -pedantic -o my_tail tail.c
```

## Usage

```sh
./my_head [-n NUM] FILE
./my_tail [-n NUM] FILE
```

If `-n NUM` is omitted, each program uses 10 lines. `NUM` must be positive.
For example:

```sh
./my_head ca-net.csv
./my_head -n 20 ca-net.csv
./my_tail ca-net.csv
./my_tail -n 5 ca-net.csv
```

## How the programs work

Both programs parse arguments in `main` using `argc` and `argv`. They accept
either a file name alone or the `-n NUM FILE` form. `strcmp` checks the option,
and `atoi` converts the line count. Incorrect argument forms and non-positive
line counts produce an error and a non-zero exit status.

Both programs open the requested file with `open(FILE, O_RDONLY)`. The returned
file descriptor is used for file operations. They check for errors from system
calls, report system errors with `perror`, and close the descriptor with
`close` before successful completion.

### `head.c` — first lines

`my_head` reads the file sequentially, one byte at a time, using `read`. Each
byte is sent to standard output using `write`. It counts newline characters
(`'\n'`) and stops after the requested number of lines or at end-of-file,
whichever comes first. If the file contains fewer lines than requested, it
prints the entire file.

### `tail.c` — last lines

`my_tail` uses `lseek` to find the file's size and then moves backward from the
end, reading bytes and counting newline characters until it finds the start of
the requested final lines or reaches the beginning of the file. It accounts
for a trailing newline so that it does not count that final terminator as an
additional empty line. It then seeks to the selected starting position and
copies the remainder of the file to standard output with `read` and `write`.
This backward search relies on `lseek`, so the input must be a seekable file.

## Tests

After compiling both programs, run:

```sh
bash test.sh
```

The script runs 12 checks against `ca-net.csv` and reports the number passed.

---

# Versión en español

Este repositorio contiene dos programas pequeños en C que reproducen el
comportamiento básico de los comandos Unix `head` y `tail`. Se desarrollaron
para una práctica de programación de sistemas sobre entrada/salida de archivos
de bajo nivel y llamadas al sistema operativo.

Los programas utilizan descriptores de archivo y las funciones `open`, `read`,
`write`, `lseek` y `close`, en lugar de E/S de archivos con búfer como `fopen`
o `fgets`. El contenido se escribe en la salida estándar (descriptor `1`) y
los mensajes de diagnóstico se escriben en la salida de error estándar.

## Archivos

- `head.c`: implementación de `my_head`, que muestra las primeras líneas de un
  archivo.
- `tail.c`: implementación de `my_tail`, que muestra las últimas líneas de un
  archivo.
- `ca-net.csv`: archivo de ejemplo utilizado por las pruebas.
- `test.sh`: compara la salida de los programas con los comandos del sistema
  `head` y `tail`, y comprueba casos de argumentos no válidos.

## Compilación

Desde el directorio del repositorio, compila cada programa con GCC:

```sh
gcc -Wall -Wextra -pedantic -o my_head head.c
gcc -Wall -Wextra -pedantic -o my_tail tail.c
```

## Uso

```sh
./my_head [-n NUM] ARCHIVO
./my_tail [-n NUM] ARCHIVO
```

Si se omite `-n NUM`, cada programa utiliza 10 líneas. `NUM` debe ser positivo.
Por ejemplo:

```sh
./my_head ca-net.csv
./my_head -n 20 ca-net.csv
./my_tail ca-net.csv
./my_tail -n 5 ca-net.csv
```

## Naturaleza de las operaciones de bajo nivel

Las operaciones `open`, `read`, `write`, `lseek` y `close` son interfaces de
E/S de bajo nivel que solicitan servicios del sistema operativo. En Linux, las
bibliotecas de C proporcionan las funciones que permiten realizar estas
llamadas desde un programa en espacio de usuario; el sistema operativo gestiona
el acceso efectivo al archivo y mantiene la posición de lectura/escritura.
Esto contrasta con funciones de E/S con búfer como `fopen` y `fgets`, que
ofrecen una abstracción de nivel superior.

Al abrir un archivo, `open` devuelve un descriptor entero que identifica el
archivo para las operaciones posteriores. `read` y `write` trabajan con bytes
y avanzan la posición del archivo conforme a los bytes leídos o escritos.
`lseek` permite cambiar esa posición explícitamente y, por ello, se puede usar
para buscar desde el final del archivo. `close` libera el descriptor cuando
ya no se necesita. Estas llamadas pueden fallar: normalmente devuelven `-1` y
establecen `errno`; `perror` muestra el mensaje asociado al error. En cambio,
`read` devuelve `0` al alcanzar el final del archivo. En estos programas, los
datos se escriben en el descriptor `1`, que corresponde a la salida estándar.

Funciones como `strcmp` y `atoi` son funciones de biblioteca de C utilizadas
para procesar los argumentos; no realizan E/S de archivos.

## Funcionamiento de los programas

Ambos programas procesan los argumentos en `main` mediante `argc` y `argv`.
Aceptan un nombre de archivo sin opciones o la forma `-n NUM ARCHIVO`.
`strcmp` comprueba la opción y `atoi` convierte el número de líneas. Los
argumentos incorrectos y los números de líneas no positivos producen un
mensaje de error y un estado de salida distinto de cero.

Los dos programas abren el archivo solicitado con `open(ARCHIVO, O_RDONLY)`.
Utilizan el descriptor devuelto para operar sobre el archivo, comprueban los
errores de las llamadas al sistema, informan de errores del sistema con
`perror` y cierran el descriptor con `close` antes de finalizar correctamente.

### `head.c`: primeras líneas

`my_head` lee el archivo secuencialmente, byte a byte, mediante `read`. Cada
byte se envía a la salida estándar con `write`. Cuenta los caracteres de nueva
línea (`'\n'`) y se detiene al escribir el número de líneas solicitado o al
llegar al final del archivo, lo que ocurra primero. Si el archivo contiene
menos líneas de las solicitadas, muestra el archivo completo.

### `tail.c`: últimas líneas

`my_tail` usa `lseek` para encontrar el tamaño del archivo y después retrocede
desde el final, leyendo bytes y contando caracteres de nueva línea hasta
encontrar el inicio de las últimas líneas solicitadas o llegar al principio
del archivo. Tiene en cuenta una nueva línea final para no contarla como una
línea vacía adicional. Después se posiciona al inicio encontrado y copia el
resto del archivo a la salida estándar mediante `read` y `write`. Esta búsqueda
hacia atrás requiere `lseek`, por lo que el archivo debe permitir el acceso
aleatorio.

## Pruebas

Después de compilar ambos programas, ejecuta:

```sh
bash test.sh
```

El script realiza 12 comprobaciones con `ca-net.csv` e informa del número de
pruebas superadas.

## Detalle del flujo del código

### `head.c`

1. Inicializa el límite en 10. Con un argumento usa ese argumento como archivo;
   con cuatro argumentos comprueba que la opción sea `-n`, convierte el número
   mediante `atoi` y toma el último argumento como archivo.
2. Rechaza combinaciones de argumentos incorrectas y números menores o iguales
   a cero; después abre el archivo en modo de solo lectura.
3. Lee un byte cada vez con `read` y lo escribe inmediatamente en la salida
   estándar con `write`. Solo incrementa el contador cuando el byte leído es
   `'\n'`.
4. Se detiene al contar el número de saltos de línea solicitado o al llegar al
   final del archivo. Por eso también muestra archivos más cortos que el límite
   y una última línea que no tenga salto de línea final.
5. Si ocurre un error de apertura, lectura o escritura, informa del error; al
   terminar correctamente cierra el descriptor.

### `tail.c`

1. Analiza los argumentos y valida el número de líneas igual que `head.c`, y
   abre el archivo para lectura.
2. Usa `lseek(fd, 0, SEEK_END)` para obtener la posición final, que también
   indica el tamaño del archivo. En un archivo no vacío inspecciona el último
   byte; si es `'\n'`, comienza el recorrido hacia atrás en el byte anterior
   para no contar el terminador final como una línea vacía adicional.
3. Se desplaza a cada posición anterior con `lseek` y lee un byte. Cuenta los
   saltos de línea encontrados. Cuando alcanza el número solicitado, selecciona
   como inicio de salida el byte siguiente al salto de línea correspondiente.
   Si llega al byte cero antes, usa el principio del archivo.
4. Vuelve a posicionarse en el inicio elegido y lee y escribe bytes hasta EOF.
   En un archivo vacío, el inicio permanece en cero y no hay contenido que
   mostrar. El uso de `lseek` requiere un archivo con acceso aleatorio.
