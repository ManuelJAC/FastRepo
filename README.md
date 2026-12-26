# Ruta de repostaje

## Dependencias (Ubuntu / Debian)
    sudo apt install build-essential cmake git qt6-base-dev qt6-webengine-dev

## Compilar, probar y ejecutar
    cmake -S . -B build
    cmake --build build -j
    ctest --test-dir build
    ./build/ruta_repostaje

Los puntos pendientes están marcados con `TODO(faseN)`:  grep -rn "TODO" src tests

## Email
    se debe debe de configurar el email dentro de  ~/.config/RutaRepostaje/RutaRepostaje.conf
