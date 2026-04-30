#include <stdlib.h>
#include <stdio.h>

#define LOOPS 100
#define MAXSIZE 256

int main(int argc, char **argv)
{
    int count = 0;
    char *pointer = NULL;

    for (count = 0; count < LOOPS; count++)
    {
        pointer = (char *)malloc(sizeof(char) * MAXSIZE);
        // fix: liberar la memoria en el bucle
        //free(pointer);
    }

    free(pointer); // leak: solo la ultima direccion es liberada, el resto se pierden

    return count;
}
