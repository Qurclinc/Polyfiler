# Build Guide

This document explains how to build the project locally on Linux and Windows using Make.

---

## Project Structure

```
.
├── build
│   └── (build artifacts will appear here)
├── BUILD.md
├── main.cpp
├── Makefile
├── polyfiler.cpp
├── polyfiler.hpp
├── settings.cpp
├── settings.hpp
├── stb_image.h
├── stb_image_write.h
└── stb_impl.cpp
```

- **build/** – directory for compiled object files and final binary  
- **stb_image.h** and **stb_image_write.h** – third-party single-header libraries  
- **stb_impl.cpp** – implementation file for STB headers  
- **Makefile** – build configuration  
- **main.cpp**, **polyfiler.cpp**, **settings.cpp** – project sources

---

## Requirements

### Linux
- ```g++``` (with C++20 standard support)
- ```make```

Example (Debian/Ubuntu):
```
sudo apt install build-essential
```

### Windows
- ```MinGW-w64``` or ```MSYS2``` with ```g++``` and ```make``` available in PATH

---

## Build

From the project root directory, run:

```
make
```

The resulting binary will be placed in:

```
build/polyfiler        (Linux)
build/polyfiler.exe    (Windows)
```

---

## Clean Build Artifacts

To remove all build files:

```
make clean
```

This will remove the ```build/``` directory.

---

## Output Directory

The Makefile is configured to build into the ```build/``` directory:

- Object files: ```build/*.o```  
- Final binary: ```build/polyfiler``` or ```build/polyfiler.exe```  

---

## Troubleshooting

### g++ not found
Ensure your compiler is installed and available in PATH:

```
g++ --version
```

### Clean rebuild

If you encounter strange linker or object file issues:

```
make clean
make
```

---

## Notes

- The project uses C++20 (```-std=c++20```).
- Third-party dependencies (STB) are vendored inside the repository.
- No external libraries are required to build.
- All needed binary files are provided with application.