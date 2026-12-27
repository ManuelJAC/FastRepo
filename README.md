# FastRepo

**FastRepo** es una aplicación de escritorio para planificar rutas de conducción y encontrar gasolineras recomendadas para repostar.

Permite introducir un origen y un destino, elegir el tipo de combustible y calcular la ruta. Después muestra las gasolineras cercanas, organiza las recomendaciones por tramos y destaca la mejor opción según el precio y el desvío necesario.

## Características

- Cálculo de rutas a partir de origen y destino.
- Selección de Gasóleo A, Gasolina 95 o Gasolina 98.
- Consulta de precios y horarios de gasolineras.
- Filtrado de estaciones cercanas a la ruta.
- División de la ruta en tramos.
- Selección de la mejor estación abierta de cada tramo.
- Comparación del precio teniendo en cuenta el desvío.
- Visualización de la ruta y las estaciones en un mapa interactivo.
- Tabla con las paradas recomendadas.
- Caché local de las estaciones y los datos de las rutas.
- Interfaz oscura creada con Qt.

## Tecnologías

- C++17
- CMake
- Qt 6
  - Core
  - Network
  - Widgets
  - WebEngineWidgets
  - Test
- Leaflet para mostrar el mapa
- OpenStreetMap como proveedor de mapas
- Nominatim para convertir direcciones en coordenadas
- OSRM para calcular rutas
- Datos públicos de precios del Ministerio

## Funcionamiento

### 1. Introducir origen y destino

El usuario escribe una dirección de origen y otra de destino en la ventana principal y selecciona el combustible.

### 2. Buscar las coordenadas

`NominatimGeocoder` convierte las direcciones en coordenadas geográficas:

```text
Dirección
   ↓
Latitud y longitud
```

### 3. Calcular la ruta

`OsrmRouteProvider` utiliza las coordenadas para solicitar una ruta al servidor OSRM. El resultado contiene:

- Lista de puntos geográficos.
- Distancia total.
- Duración estimada.

### 4. Obtener las gasolineras

`MineturStationRepository` obtiene el listado de gasolineras.

Primero consulta el caché local. Si no existen datos válidos en caché, descarga la información mediante `HttpClient` y actualiza el archivo guardado.

### 5. Filtrar las estaciones

`StationFilter` conserva las gasolineras que:

- Ofrecen el combustible seleccionado.
- Tienen una posición válida.
- Se encuentran suficientemente cerca de la ruta.

Para cada estación calcula su posición aproximada sobre la ruta y el desvío necesario para llegar hasta ella.

### 6. Seleccionar las mejores estaciones

`BestPerStretchStrategy` divide la ruta en tramos y busca la mejor estación abierta dentro de cada uno.

Para decidir cuál es mejor, calcula un precio efectivo que combina:

- Precio del combustible.
- Desvío desde la ruta.
- Coste estimado del viaje de ida y vuelta.

Las estaciones cerradas o con un horario inválido no participan en la selección.

### 7. Mostrar el resultado

`MapView` dibuja:

- La ruta.
- Las gasolineras cercanas.
- Las estaciones recomendadas.
- La mejor opción.
- El estado de apertura de cada estación.

`MainWindow` también muestra una tabla con:

- Kilómetro aproximado.
- Marca y dirección.
- Precio por litro.
- Distancia de desvío.

Al seleccionar una estación en la tabla, el mapa se desplaza hasta su posición y abre su información.

## Arquitectura

La aplicación está organizada en varias capas:

```text
src/
├── app/       Coordinación de las operaciones
├── domain/    Modelos y lógica de cálculo
├── services/  Acceso a APIs, caché y recursos externos
└── ui/        Interfaz gráfica y mapa
```

### `app`

`RoutePlannerController` coordina el geocodificador, el proveedor de rutas, el repositorio de gasolineras y la estrategia de selección.

### `domain`

Contiene los modelos principales:

- `GeoPoint`
- `GasStation`
- `Route`
- `RouteStation`
- `RefuelPlan`

También contiene el filtrado de estaciones y las estrategias de selección.

### `services`

Implementa:

- Consultas HTTP.
- Caché en disco.
- Lectura de datos de gasolineras.
- Geocodificación.
- Cálculo de rutas.

### `ui`

Contiene:

- `MainWindow`: ventana principal y tabla de paradas.
- `MapView`: mapa, ruta y marcadores.
- Los recursos visuales y la hoja de estilos de la interfaz.

## Dependencias

En Ubuntu o Debian:

```bash
sudo apt install build-essential cmake git qt6-base-dev qt6-webengine-dev
```

## Compilación

Desde la raíz del proyecto:

```bash
cmake -S . -B build
cmake --build build -j
```

Después se puede ejecutar:

```bash
./build/FastRepo
```

## Configuración

La aplicación necesita configurar el correo electrónico utilizado por `HttpClient` en:

```text
~/.config/RutaRepostaje/RutaRepostaje.conf
```

Ejemplo:

```ini
[email]
```

La configuración puede incluir además parámetros como:

- URLs de las APIs.
- Duración de la caché.
- Longitud aproximada de los tramos.
- Distancia máxima de desvío.

## Tests

El proyecto incluye tests para comprobar:

- Cálculos geográficos.
- Filtrado y optimización de gasolineras.
- Conversión de precios.
- Lectura de datos JSON.
- Interpretación de horarios.
- Identificación de estaciones abiertas.

Para compilar y ejecutar todos los tests:

```bash
cmake -S . -B build
cmake --build build -j
ctest --test-dir build --output-on-failure
```

Para ejecutar un test concreto:

```bash
ctest --test-dir build -R test_parser --output-on-failure
```

También se pueden ejecutar directamente:

```bash
./build/tests/test_geo
./build/tests/test_optimizer
./build/tests/test_parser
```
