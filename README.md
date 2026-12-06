# RGL - Regular Library

RGL (Regular Library) is a freestanding C++ library without `std`, designed as a lightweight, fast-compiling alternative to the standard library that is easy to read and audit, with a focus on explicit control and high performance. Built for developers working on performance-critical systems.


## Installation

### Requirements
- Clang/GCC 20 or higher
- CMake


### Steps
```bash
git clone [https://github.com/Isra-222/rgl](https://github.com/Isra-222/rgl)
cd rgl

cmake -B build
cmake --build build

```

This process generates `librgl.a` in `build/` and the required configuration headers in `includes/config`.

## Usage

```bash
clang++ @includes/config/rgl_compile.rsp @includes/config/rgl_link.rsp -Iincludes/ example.cpp build/librgl.a -o example

./example

```

Basic example

```cpp
#include "rgl/io/iostream.h"
#include "rgl/containers/smallVector.h"

int main() {
    rgl::smallVector<int, 4> nums;
    nums.push_back(10);
    nums.push_back(20);
    nums.push_back(30);

    rgl::out << "Elements in local buffer: " << nums.size()
             << ", first: " << nums[0] << rgl::endl;
    return 0;
}

```

Compilation Flags

- __RGL_SHARED_BUILD__: Warning: not working yet.
- __RGL_STATIC_FLAGS__: Generates static compiler/linker flags in `includes/config/`, ideal for compiling single files.
- __RGL_BUILD_TESTS__: Builds the benchmark binarie.
- __RGL_DEBUG__: Builds the library with debug symbols.

Example:
```Bash
cmake -B build \
  -DRGL_SHARED_BUILD=0 \
  -DRGL_STATIC_FLAGS=0 \
  -DRGL_BUILD_TESTS=1 \
  -DRGL_DEBUG=1
```


## Acknowledgments

**Random module by**: Ryo Suzuki [reputeless@gmail.com](https://www.google.com/search?q=mailto%3Areputeless%40gmail.com) for *Xoshiro PRNG*

repo: [https://github.com/Reputeless/Xoshiro-cpp.git](https://github.com/Reputeless/Xoshiro-cpp.git)

**Distribution module by**: Daniel Lemire [https://github.com/lemire](https://github.com/lemire)
repo: [https://github.com/lemire/fastrange](https://github.com/lemire/fastrange)

**Hash module by**:  Nicolas De Carli [https://github.com/Nicoshev](https://github.com/Nicoshev)
repo: [https://github.com/Nicoshev/rapidhash](https://github.com/Nicoshev/rapidhash)

## License

This library is licensed under `LGPLv.2`; see the `LICENSE.txt` file for more details.
