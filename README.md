# Uso de clases y objetos en C++

Lista de objetos en C++ - Laboratorio de Informática

Lógica de Programación
Diego Lopez · Matrícula: 2026-1579

---

## Descripción

**Caso práctico:** el laboratorio de informática del Centro Educativo Los Sabios controla sus computadoras en un cuaderno y a veces asigna equipos ocupados o dañados.

**Consigna:** programar una solución de consola con una clase `Computadora` que permita registrar los equipos y controlar su uso.

**Objetivo:** desarrollar un programa en C++ que resuelva un problema real mediante clases y objetos, aplicando atributos, métodos, constructor y encapsulamiento.

## Datos de entrada

- Para cada equipo (mínimo 3, por teclado): código (texto, no puede repetirse), marca (texto) y memoria RAM en GB (entero mayor que cero).
- Opciones del menú (números enteros).
- Número del equipo a elegir de la lista.

## Proceso

1. Se piden por teclado los datos de 3 equipos. Cada uno se crea con el constructor (inicia disponible y sin daños) y se agrega a un `vector<Computadora>` con `push_back()`.
2. Se muestra un menú en bucle hasta que el usuario elige salir:

| Opción | Acción |
|---|---|
| 1 | Elegir un equipo de la lista |
| 2 | `asignar()`: solo si está disponible y sin daños |
| 3 | `liberar()`: solo si está ocupado |
| 4 | `reportarDano()`: marca el equipo como dañado (si estaba ocupado, lo libera) |
| 5 | `reparar()`: solo si está dañado |
| 6 | `mostrarInformacion()` del equipo elegido |
| 7 | Mostrar todos los equipos |
| 8 | Registrar un equipo nuevo |
| 0 | Salir |

3. Cada método valida su condición y muestra un mensaje claro cuando la operación no puede realizarse (por ejemplo: "No se puede asignar: el equipo A1 esta danado.").
4. `setMemoriaRAM()` rechaza valores menores o iguales a cero.

## Salida

Mensajes de confirmación o de error por cada operación, y cada equipo se muestra así:

```
Codigo: A1 | Marca: Dell | RAM: 8 GB | Estado: Disponible
```

Estados posibles: Disponible, Ocupado, Danado.

## Estructura de la clase Computadora

- **Atributos privados:** `codigo`, `marca`, `memoriaRAM`, `disponible`, `danada`.
- **Constructor:** recibe código, marca y RAM.
- **Get/Set:** para todos los atributos, con validación de la RAM.
- **Métodos:** `asignar()`, `liberar()`, `reportarDano()`, `reparar()`, `mostrarInformacion()`.

## Requisitos

1. Atributos privados: `codigo`, `marca`, `memoriaRAM`, `disponible` y `danada`. Cumplido en las líneas 16 a 21.
2. Constructor que reciba código, marca y RAM. Todo equipo inicia disponible y sin daños. Cumplido en la línea 27.
3. Métodos get y set, validando que la RAM sea mayor que cero. Cumplido en las líneas 32 a 69.
4. Método `asignar()`, solo para equipos disponibles y sin daños. Cumplido en la línea 74.
5. Métodos `liberar()`, `reportarDano()`, `reparar()` y `mostrarInformacion()`. Cumplido en las líneas 89, 102, 119 y 132.
6. Librería `<vector>` y `vector<Computadora>` con al menos tres objetos por teclado, agregados con `push_back()`. Cumplido en las líneas 11 y 225.
7. Menú para elegir un equipo, ejecutar las operaciones, mostrar todos los equipos y salir. Cumplido en las líneas 243 y 276 a 325.
8. Mensajes claros cuando una operación no pueda realizarse. Cumplido en las líneas 74 a 145 y 323.

## Capturas de pantalla



## Compilar y ejecutar

```
g++ -std=c++11 main.cpp -o main
./main
```
