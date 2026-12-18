# Agenda telefónica

Práctico Experimental 01 – Estructura de Datos, Unidad I, Universidad Estatal Amazónica.

La aplicación de consola permite registrar contactos, visualizar los registros, consultar por número telefónico y generar un reporte por categoría y condición de favorito. Los datos se mantienen en memoria durante la ejecución.

## Requisitos y ejecución

- Un compilador de C++ compatible con C++17 (por ejemplo, g++).
- Abrir una terminal en la carpeta del proyecto.

Compilar:

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o agenda
```

Ejecutar en Windows (PowerShell):

```powershell
.\agenda.exe
```

Ejecutar en Linux o macOS:

```bash
./agenda
```

También se puede pegar el contenido de `main.cpp` en un compilador en línea compatible con C++17.

## Menú

1. Registrar contacto.
2. Visualizar contactos.
3. Consultar por teléfono.
4. Reporte de resumen.
5. Salir.

## Estructuras y tipos utilizados

- Vector de 100 contactos (arreglo unidimensional).
- Matriz de 3 filas y 2 columnas para el reporte de categorías y favoritos.
- Registro `RegistroContacto` para agrupar los datos.
- Clases `Contacto` y `Agenda`, con atributos privados.
- Texto, carácter, entero, real y lógico. El dato real representa el tiempo estimado de una llamada en minutos.
- Conversiones con `stoi` y `stod`, validaciones y control de excepciones.

No se requiere una base de datos ni librerías externas. Utilizar datos ficticios durante las pruebas y no publicar datos personales de contactos.
