# Seshat C++ Modernization Guide

## Overview
This document outlines the modernization of Seshat from legacy C++ (C++98/03) to modern C++17 with CMake build system.

## Changes Summary

### 1. Build System: Makefile → CMake
**File**: `CMakeLists.txt`

**Benefits**:
- ✅ Cross-platform support (Windows, Linux, macOS)
- ✅ Automatic dependency detection
- ✅ Better IDE integration (Visual Studio, CLion, Qt Creator)
- ✅ Easier to maintain and scale
- ✅ Native Windows MSVC support

**Build Commands**:
```bash
# Configure
cmake -B build -DCMAKE_BUILD_TYPE=Release

# Build
cmake --build build

# Install
cmake --install build

# Clean
rm -rf build
```

### 2. Memory Management: Raw Pointers → Smart Pointers

**Before**:
```cpp
float** invcov = new float*[C*G];
float* prior = new float[C];
// ... manual cleanup
delete[] prior;
delete[] invcov;  // Incomplete cleanup
```

**After**:
```cpp
std::vector<std::vector<float>> invcov(C*G);
std::vector<float> prior(C);
// Automatic cleanup - no leaks
```

**Pattern**:
- Raw `new`/`delete` → `std::vector<T>` for dynamic arrays
- Single object pointers → `std::unique_ptr<T>`
- Shared ownership → `std::shared_ptr<T>`
- Nullable values → `std::optional<T>`

### 3. File I/O: FILE* → Modern Streams

**Before**:
```cpp
FILE* fd = fopen(filename, "r");
if(!fd) {
    fprintf(stderr, "Error\n");
    exit(-1);
}
fscanf(fd, "%d", &value);
fclose(fd);
```

**After**:
```cpp
std::ifstream file(filename);
if(!file.is_open()) {
    std::cerr << "Error\n";
    return std::nullopt;
}
file >> value;
// Automatic cleanup
```

**Benefits**:
- Exception safety
- RAII (Resource Acquisition Is Initialization)
- Type safety
- No manual resource management

### 4. Algorithms: Manual Loops → STL Algorithms

**Before**:
```cpp
for(int i=0; i<C; i++) {
    pr[i]  = pdf(c, x);
    total += pr[i];
}
for(int c=0; c<C; c++)
    pr[c] /= total;
```

**After**:
```cpp
std::vector<float> pr(C);
std::transform(pr.begin(), pr.end(), pr.begin(),
    [this, x](float&) { return pdf(c++, x); });

float total = std::accumulate(pr.begin(), pr.end(), 0.0f);
std::for_each(pr.begin(), pr.end(),
    [total](float& p) { p /= total; });
```

**Benefits**:
- More expressive
- Better compiler optimizations
- Easier to parallelize
- Less error-prone

### 5. Range-Based for Loops

**Before**:
```cpp
for(int i=0; i<nnt; i++)
    if(noterm[i])
        delete noterm[i];
```

**After**:
```cpp
for(auto& hypothesis : noterm) {
    if(hypothesis)
        hypothesis.reset();
}
```

### 6. Attributes: constexpr & [[nodiscard]]

**Example**:
```cpp
class GMM {
    // Mark computationally expensive function
    [[nodiscard]] float pdf(int c, const float* v) const;
    
    // Compile-time constants
    static constexpr float PI = 3.14159265359f;
};
```

**Benefits**:
- Compiler warnings if return value ignored
- Self-documenting code
- Compile-time evaluation where possible

### 7. std::optional for Nullable Returns

**Before**:
```cpp
int loadModel(const char* path) {
    FILE* fd = fopen(path, "r");
    if(!fd) return -1;  // Error code
    // ...
    return 0;  // Success
}
```

**After**:
```cpp
std::optional<GMMModel> loadModel(const std::string& path) {
    std::ifstream file(path);
    if(!file.is_open()) return std::nullopt;
    // ...
    return GMMModel{...};
}

// Usage
if(auto model = loadModel("path")) {
    // model has value
} else {
    // model is empty
}
```

## Migration Priority

### Phase 1 (Critical) - Start Here
- [ ] CMakeLists.txt
- [ ] gmm.h/gmm.cc (smart pointers, optional, streams)
- [ ] stroke.h/stroke.cc (vector instead of raw pointer array)
- [ ] hypothesis.h/hypothesis.cc

### Phase 2 (Important)
- [ ] sample.h/sample.cc (FILE* → ifstream)
- [ ] symfeatures.cc (FILE* → ifstream)
- [ ] All header guards → `#pragma once`

### Phase 3 (Nice to Have)
- [ ] Replace manual loops with STL algorithms
- [ ] Add constexpr/[[nodiscard]] attributes
- [ ] Add comprehensive error handling
- [ ] Add unit tests

## Compiler Flags

### Windows (MSVC)
```cmake
add_compile_options(/W4 /WX)  # Warnings as errors
```

### Linux/macOS (GCC/Clang)
```cmake
add_compile_options(-Wall -Wextra -Wpedantic -Werror=unused-result)
```

## Testing Build

```bash
# Create build directory
mkdir build && cd build

# Configure (Linux/macOS)
cmake -DCMAKE_BUILD_TYPE=Release ..

# Configure (Windows)
cmake -G "Visual Studio 17 2022" -DCMAKE_BUILD_TYPE=Release ..

# Build
cmake --build . --config Release

# Test
./seshat -c ../Config/CONFIG -i ../SampleMathExps/exp.scgink
```

## Common Patterns

### Converting `new[]` to `std::vector`
```cpp
// OLD
float* arr = new float[size];
arr[i] = value;
delete[] arr;

// NEW
std::vector<float> arr(size);
arr[i] = value;
// No manual cleanup needed
```

### Converting `new` to `std::unique_ptr`
```cpp
// OLD
GMM* model = new GMM(path);
// ... use model
delete model;

// NEW
auto model = std::make_unique<GMM>(path);
// ... use model
// Automatic cleanup
```

### Converting FILE operations
```cpp
// OLD
FILE* fd = fopen(path, "r");
fscanf(fd, "%d %d", &a, &b);
fclose(fd);

// NEW
std::ifstream file(path);
file >> a >> b;
// Automatic close
```

## Performance Notes

- `std::vector` has near-zero overhead vs manual arrays
- Smart pointers add minimal overhead (typically one extra pointer)
- Modern compiler optimizations often eliminate abstraction costs
- C++17 features like structured bindings improve readability without performance cost

## References

- [C++17 Standard](https://en.cppreference.com/w/)
- [CMake Documentation](https://cmake.org/cmake/help/latest/)
- [Herb Sutter's GotW](https://herbsutter.com/gotw/)
- [C++ Core Guidelines](http://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
