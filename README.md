# Sistema de Sucesion Familiar (Arbol Binario en C++)

Prototipo desarrollado en C++ para gestionar la jerarquia y linea de sucesion automatica del jefe de una familia mediante un arbol binario cargado desde un archivo `.csv`, sin el uso de `std::vector`.

## Funcionalidades Implementadas
1. **Carga desde CSV a arbol binario:** Lee los miembros y vincula automaticamente cada sucesor con su jefe (`id_boss`) utilizando memoria dinamica y listas enlazadas manuales.
2. **Visualizacion de la linea de sucesion:** Muestra la jerarquia actual filtrando unicamente a los miembros vivos, indicando edad, genero, estado de libertad y rol de liderazgo.
3. **Asignacion automatica del jefe:** Evalua de forma automatica el relevo por muerte, encarcelamiento o limite de edad (> 70 años), recorriendo descendientes, compañeros sucesores (hermanos), tios, jefes cercanos con dos sucesores libres y respaldo temporal desde prision hasta que exista un sucesor libre.
4. **Edicion de nodos:** Permite modificar cualquier atributo de un miembro excepto su `id` y su `id_boss`, recalculando la sucesion inmediatamente despues del cambio.

## Estructura del Proyecto
- `bin/`: Contiene los datos iniciales de prueba (`family_data.csv`) y el ejecutable compilado (`mafia_system.exe`).
- `src/`: Contiene exclusivamente el codigo fuente del proyecto (`.h` y `.cpp`).

## Compilacion y Ejecucion
Desde la carpeta raiz del proyecto:

```bash
g++ -std=c++17 src/main.cpp src/csv_parser.cpp src/succession_manager.cpp -o bin/mafia_system.exe
./bin/mafia_system.exe