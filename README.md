# Uso-de-clases-y-objetos

Lista de objetos en C++ - Laboratorio de Informática

Logica de Programacion

Diego Lopez
Matrícula: 2026-1579

Descripción
Caso práctico: el laboratorio de informática. El laboratorio de informática del Centro Educativo Los
Sabios controla sus computadoras en un cuaderno y a veces asigna equipos ocupados o dañados.

Consigna: programa una solución de consola con una clase Computadora que permita registrar los
equipos y controlar su uso.

Objetivo: Desarrollar un programa en C++ que resuelva un problema real mediante clases y objetos, aplicando
atributos, métodos, constructor y encapsulamiento.

Datos de entrada
Para cada equipo (mínimo 3, introducidos por teclado):
Código (texto, no puede repetirse)
Marca (texto)
Memoria RAM en GB (entero mayor que cero)
Opciones del menú (números enteros).
Número del equipo a elegir de la lista.

Proceso
1~ Se piden por teclado los datos de 3 equipos. Cada uno se crea con el constructor (inicia disponible y sin daños) y se agrega a un vector<Computadora> con push_back().

2~ Se muestra un menú en bucle hasta que el usuario elige salir:

Opción	Acción
1	Elegir un equipo de la lista
2	asignar(): solo si está disponible y sin daños
3	liberar(): solo si está ocupado
4	reportarDano(): marca el equipo como dañado (si estaba ocupado, lo libera)
5	reparar(): solo si está dañado
6	mostrarInformacion() del equipo elegido
7	Mostrar todos los equipos
8	Registrar un equipo nuevo
0	Salir

3~ Cada método valida su condición y muestra un mensaje claro cuando la operación no puede realizarse (por ejemplo: "No se puede asignar: el equipo A1 esta danado.").

4~ setMemoriaRAM() rechaza valores menores o iguales a cero.

Estructura de la clase Computadora
Atributos privados: codigo, marca, memoriaRAM, disponible, danada.
Constructor: recibe código, marca y RAM.
Get/Set: para todos los atributos, con validación de la RAM.
Métodos: asignar(), liberar(), reportarDano(), reparar(), mostrarInformacion().

Requisitos
1. Atributos privados: codigo, marca, memoriaRAM, disponible y danada. Cumplido en la linea 17.
   
2. Constructor que reciba código, marca y RAM. Todo equipo inicia disponible y sin daños. Cumplido en la linea 29.
   
3. Métodos get y set, validando que la RAM sea mayor que cero. Cumplido en la linea 42.
   
4. Método asignar(), solo para equipos disponibles y sin daños. Cumplido en la linea 74.
   
5. Métodos liberar() (equipo ocupado), reportarDano(), reparar() y mostrarInformacion(). Cumplido en la linea 89.

6. Incluir la librería <vector> y almacenar en un vector<Computadora> al menos tres objetos con
datos introducidos por teclado, agregados con push_back(). Cumplido en la linea 188.

7. Menú para elegir un equipo, ejecutar las operaciones, mostrar todos los equipos y salir. Cumplido en la linea 231.
    
8. Mensajes claros cuando una operación no pueda realizarse. Cumplido en la linea 279.
