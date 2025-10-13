# Workshop GitHub Uploader

## Description
Ce logiciel C++ permet d’ajouter automatiquement toutes vos sources et documents du Workshop sur GitHub.

## Structure
- `src/main.cpp` → code principal
- `CMakeLists.txt` → build
- `config.json` → chemin repo + message commit

## Build & Run (Cross-platform)

### Linux
```bash
mkdir build
cd build
cmake ..
make
./workshop_uploader
