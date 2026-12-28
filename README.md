# StackAllocator

A lightweight, header-only stack-buffer allocator for C++20, compatible with STL containers.

## Features

* **Header-only** — a single file (`include/StackAllocator.hpp`), no `.lib`/`.dll` build required.
* **Separate buffer ownership** — storage lives in a non-copyable `AllocatorBuffer<N>` backed by `std::byte`, aligned to `alignas(std::max_align_t)` with compile-time size validation via `static_assert`.
* **STL-compatible** — implements `std::allocator_traits` requirements, `rebind` support (including node-based containers such as `std::list`), and propagation flags for move and swap operations.
* **Alignment & bounds checking** — handles alignment via `std::align` and checks for buffer bounds.
* **LIFO deallocation** — `deallocate` reclaims memory when freeing the most recently allocated block.

## Requirements

* A **C++20**-compatible compiler (MSVC, GCC, or Clang).
* **CMake >= 3.16** *(only if integrating via CMake)*.

## Project Structure

```text
StackAllocator/
├── include/
│   └── StackAllocator.h
├── CMakeLists.txt
├── README.md
└── .gitignore
```

## Integration

### Option 1: Single header

Copy `include/StackAllocator.h` into your project and add `#include "StackAllocator.h"` with C++20 enabled.

### Option 2: CMake (`add_subdirectory`)

```cmake
add_subdirectory(path/to/StackAllocator)
target_link_libraries(my_app PRIVATE stack_allocator::stack_allocator)
```

*(If the folder is located outside your main project directory, pass a binary directory as the second argument: `add_subdirectory("C:/path/to/StackAllocator" "${CMAKE_BINARY_DIR}/stack_allocator")`.)*

### Option 3: CMake (`FetchContent`)

```cmake
include(FetchContent)

FetchContent_Declare(
    stack_allocator
    GIT_REPOSITORY [https://github.com/ermoskonikita/StackAllocator.git](https://github.com/ermoskonikita/StackAllocator.git)
    GIT_TAG main
)

FetchContent_MakeAvailable(stack_allocator)
target_link_libraries(my_app PRIVATE stack_allocator::stack_allocator)
```

Linking `stack_allocator::stack_allocator` automatically adds `include/` to your include paths and requires at least C++20 for the consuming target.

## Usage Example

```cpp
#include <iostream>
#include <list>
#include <vector>
#include "StackAllocator.h"

int main() {
    AllocatorBuffer<1024> buffer;
    StackAllocator<int, 1024> alloc(buffer);

    {
        std::vector<int, StackAllocator<int, 1024>> vec(alloc);
        vec.reserve(8); // Avoid reallocations leaving unused space in the buffer

        for (int i = 0; i < 8; ++i) {
            vec.push_back(i);
        }

        std::cout << "Vector size: " << vec.size() << '\n';
    } // Freed in LIFO order

    std::list<int, StackAllocator<int, 1024>> list(alloc);
    list.push_back(10);
    list.push_back(20);

    return 0;
}
```

> `AllocatorBuffer<N>` must outlive every allocator and container referencing it.

## License

This project is licensed under the MIT License.