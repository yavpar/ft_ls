# CLAUDE.md — Guía del proyecto libft

## Descripción del proyecto
Librería C personal (estilo 42). Contiene utilidades de strings, memoria,
listas enlazadas, printf propio, gestión de errores y más.

## Estructura del proyecto
```
libft/
├── CLAUDE.md
├── Makefile
├── libft.h
├── src/
│   ├── ft_printf/       # printf propio
│   ├── linked_lists/    # listas simples, dobles, circulares
│   ├── memory/          # gestión y liberación de memoria
│   ├── error/           # manejo de errno, perror, strerror
│   └── utils/           # funciones auxiliares
└── tests/               # pruebas unitarias
```

## Convenciones de código
- Norma 42: funciones de máximo 25 líneas, 5 variables por función
- Sin warnings de compilación: `gcc -Wall -Wextra -Werror`
- Prefijo `ft_` en todas las funciones públicas
- Sin memoria sin liberar (valgrind clean)

## Estado actual del proyecto
- [x] ft_printf básico (solo %s, %d, %c, %p, %x, %u, %%?)
- [x] Listas simples (t_list)
- [x] Funciones variádicas de liberación (char*, char**)
- [x] ft_printf — gestión robusta de flags y formato
- [ ] Listas doblemente enlazadas (t_dlist)
- [ ] Listas circulares (t_clist)
- [ ] Gestión de memoria mejorada
- [ ] Gestión de errores (errno, perror, strerror)

## Reglas para Claude
- Trabajar UN módulo a la vez, nunca mezclar cambios de distintos módulos
- Antes de escribir código, proponer la API (firmas de funciones) y esperar aprobación
- Cada función nueva debe ir acompañada de su prototipo en libft.h
- Respetar estrictamente la Norma 42
- Al finalizar cada módulo, actualizar la sección "Estado actual"

## Prioridad de mejoras (en orden)
1. ft_printf — flags y formato
2. Listas dobles y circulares
3. Gestión de memoria variádica robusta
4. Gestión de errores