# Laboratorio 2 — Microprocesadores

Práctica en **C** sobre generación y procesamiento de muestras en un sistema Cortex-M4.

## Funcionalidad

- Genera una señal cosenoidal de 100 Hz desde SysTick, con una interrupción cada milisegundo.
- Agrupa las muestras en bloques de 128 usando buffers alternados.
- Calcula el promedio y el valor RMS de cada bloque y guarda los resultados en una cola limitada.

## Contenido

- `Project/main.c`: generación de muestras, buffers y cálculos.
- `Laboratorio 2 - Micro.pdf`: reporte de la práctica.
- Archivos `.csolution.yml` y `.cproject.yml`: configuración CMSIS para ARMCM4.

## Requisitos y compilación

Se requiere CMSIS-Toolbox 2.12 o compatible y ARM Compiler 6 (AC6).

```bash
csolution convert Lab2_Angel_24003664.csolution.yml
cbuild Lab2_Angel_24003664.csolution.yml -c Project.Debug+ARMCM4
```
