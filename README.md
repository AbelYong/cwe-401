# CWE-401 Missing Release of Memory after Effective Lifetime #

Esta vulnerabilidad consiste en que por medio de una programación incorrecta, el programa no realiza un seguimiento suficiente ni libera la memoria asignada después de su uso, lo que consume lentamente la
memoria restante.

La mayoría de las pérdidas de memoria resultan en problemas generales de confiabilidad del software, pero si un atacante puede desencadenar intencionalmente una pérdida de memoria, el atacante podría lanzar un ataque de denegación de servicio (al bloquear el programa) o aprovechar otro comportamiento inesperado del programa resultante de una falla de condición de memoria baja.

## Requisitos ##

* OS: Ubuntu Server 16 (32 bits)
* gcc
* valgrind

## Practica ##

Instale Valgrind si no lo tiene:

```bash
sudo apt-get install valgrind
```

Compile el programa:

```bash
 gcc programa.c -o programa.out -fno-stack-protector -z execstack -ggdb
```

Ejecute el programa con valgrind:

```bash
valgrind --tool=memcheck --leak-check=full ./programa.out
```

Valgrind analizara la memoria debera ver un resultado como este:

```text
==14819== Memcheck, a memory error detector
==14819== Copyright (C) 2002-2015, and GNU GPL'd, by Julian Seward et al.
==14819== Using Valgrind-3.11.0 and LibVEX; rerun with -h for copyright info
==14819== Command: ./programa.out
==14819== 
==14819== 
==14819== HEAP SUMMARY:
==14819==     in use at exit: 25,344 bytes in 99 blocks
==14819==   total heap usage: 100 allocs, 1 frees, 25,600 bytes allocated
==14819== 
==14819== 25,344 bytes in 99 blocks are definitely lost in loss record 1 of 1
==14819==    at 0x402C17C: malloc (in /usr/lib/valgrind/vgpreload_memcheck-x86-linux.so)
==14819==    by 0x8048461: main (programa.c:14)
==14819== 
==14819== LEAK SUMMARY:
==14819==    definitely lost: 25,344 bytes in 99 blocks
==14819==    indirectly lost: 0 bytes in 0 blocks
==14819==      possibly lost: 0 bytes in 0 blocks
==14819==    still reachable: 0 bytes in 0 blocks
==14819==         suppressed: 0 bytes in 0 blocks
==14819== 
==14819== For counts of detected and suppressed errors, rerun with: -v
==14819== ERROR SUMMARY: 1 errors from 1 contexts (suppressed: 0 from 0)
```

En *heap summary* dice que se perdieron 99 bloques para un total de 25,3444 bytes al terminar. **definitely lost** significa que hay un *memory leak*. Especificamente, valgrind nos indica que el problema esta en la instruccion malloc, en la funcion main, en la linea 14 de programa.c 
