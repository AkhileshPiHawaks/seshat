# Building Seshat on Windows & Linux

## Prerequisites

### Windows
- Visual Studio 2019 or later (with C++ workload)
- CMake 3.15+ (https://cmake.org/download/)
- Xerces-C++ library
- Git for Windows

### Linux (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake git libxerces-c-dev libxerces-c3.2
```

### Linux (Fedora/RHEL)
```bash
sudo dnf install gcc-c++ cmake git xerces-c-devel
```

### macOS
```bash
brew install cmake xerces-c
```

## Quick Start

### Linux Build
```bash
git clone https://github.com/AkhileshPiHawaks/seshat.git
cd seshat
git checkout modernize/cmake-cpp17

# Configure
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..

# Build
cmake --build .

# Test
./seshat -c ../Config/CONFIG -i ../SampleMathExps/exp.scgink

# Install (optional)
sudo cmake --install .
```

### Windows Build (PowerShell)
```powershell
git clone https://github.com/AkhileshPiHawaks/seshat.git
cd seshat
git checkout modernize/cmake-cpp17

# Configure with Visual Studio 2022
mkdir build
cd build
cmake -G "Visual Studio 17 2022" -DCMAKE_BUILD_TYPE=Release ..

# Build
cmake --build . --config Release

# Test
.\Release\seshat.exe -c ..\Config\CONFIG -i ..\SampleMathExps\exp.scgink

# Install (optional)
cmake --install . --config Release
```

## Installing Xerces-C

### Windows (vcpkg)
```powershell
# Install vcpkg
git clone https://github.com/Microsoft/vcpkg.git
.\vcpkg\bootstrap-vcpkg.bat

# Install Xerces-C
.\vcpkg\vcpkg install xerces-c:x64-windows

# Use with CMake
cmake -G "Visual Studio 17 2022" -DCMAKE_TOOLCHAIN_FILE=.\vcpkg\scripts\buildsystems\vcpkg.cmake ..
```

### Windows (Manual)
1. Download from https://xerces.apache.org/xerces-c/download.cgi
2. Extract to `C:\Program Files\xerces-c` (or similar)
3. Set environment variable:
   ```powershell
   $env:XercesC_ROOT = "C:\Program Files\xerces-c"
   ```

### Linux (Package Manager)
```bash
# Ubuntu/Debian
sudo apt-get install libxerces-c-dev

# Fedora/RHEL
sudo dnf install xerces-c-devel

# macOS
brew install xerces-c
```

## Build Variants

### Release Build (Optimized)
```bash
mkdir build-release
cd build-release
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build .
```

### Debug Build (Debugging)
```bash
mkdir build-debug
cd build-debug
cmake -DCMAKE_BUILD_TYPE=Debug ..
cmake --build .
```

### With Custom Compiler
```bash
# Using GCC
cmake -DCMAKE_CXX_COMPILER=/usr/bin/g++-11 -DCMAKE_C_COMPILER=/usr/bin/gcc-11 ..

# Using Clang
cmake -DCMAKE_CXX_COMPILER=/usr/bin/clang++ -DCMAKE_C_COMPILER=/usr/bin/clang ..
```

## Troubleshooting

### CMake not found (Windows)
1. Download CMake from https://cmake.org/download/
2. Add to PATH or use full path:
   ```powershell
   "C:\Program Files\CMake\bin\cmake.exe" -G "Visual Studio 17 2022" ..
   ```

### Xerces-C not found
1. Verify installation:
   ```bash
   # Linux
   pkg-config --cflags --libs xerces-c
   
   # Windows
   dir "C:\Program Files\xerces-c"
   ```
2. Set environment variable and try again

### Compilation errors
1. Ensure C++17 compiler:
   ```bash
   g++ --version  # Should be 7.0+
   clang++ --version  # Should be 5.0+
   ```
2. Update CMake:
   ```bash
   cmake --version  # Should be 3.15+
   ```

## IDE Integration

### Visual Studio Code
1. Install C/C++ extension
2. Install CMake Tools extension
3. Open folder in VS Code
4. Select kit (Visual Studio or GCC)
5. Build with Ctrl+Shift+B

### Visual Studio
1. File → Open → Folder
2. Select seshat folder
3. Visual Studio auto-detects CMakeLists.txt
4. Build → Build All (Ctrl+Shift+B)

### CLion
1. File → Open
2. Select seshat folder
3. CLion auto-configures CMake
4. Build → Build Project (Ctrl+F9)

## Usage After Build

```bash
# Basic recognition
./seshat -c Config/CONFIG -i SampleMathExps/exp.scgink -o output.inkml

# With rendering
./seshat -c Config/CONFIG -i SampleMathExps/exp.scgink -r render.pgm

# With graph export
./seshat -c Config/CONFIG -i SampleMathExps/exp.scgink -d graph.dot

# Convert DOT to PostScript
dot -o graph.ps graph.dot -Tps
```
