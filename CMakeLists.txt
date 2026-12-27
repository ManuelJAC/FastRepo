cmake_minimum_required(VERSION 3.16)
project(ruta_repostaje LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
find_package(Qt6 REQUIRED COMPONENTS Core Network Widgets WebEngineWidgets Test)

# Lógica sin interfaz gráfica: la usan la aplicación y las pruebas
add_library(core STATIC
  src/domain/Models.cpp
  src/domain/Geo.cpp
  src/domain/StationFilter.cpp
  src/domain/BestPerStretchStrategy.cpp
  src/services/HttpClient.cpp
  src/services/FileCache.cpp
  src/services/NominatimGeocoder.cpp
  src/services/OsrmRouteProvider.cpp
  src/services/MineturStationRepository.cpp
  src/app/RoutePlannerController.cpp)
target_include_directories(core PUBLIC src)
target_link_libraries(core PUBLIC Qt6::Core Qt6::Network)

add_executable(FastRepo
  src/main.cpp
  src/ui/MainWindow.cpp
  src/ui/MapView.cpp
  src/ui/Theme.cpp
  resources/resources.qrc)
target_link_libraries(FastRepo PRIVATE core Qt6::Widgets Qt6::WebEngineWidgets)

enable_testing()
add_subdirectory(tests)
