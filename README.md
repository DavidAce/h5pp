[![Ubuntu 24.04](https://github.com/DavidAce/h5pp/actions/workflows/ubuntu24.yml/badge.svg?branch=v2)](https://github.com/DavidAce/h5pp/actions/workflows/ubuntu24.yml)
[![Ubuntu 26.04](https://github.com/DavidAce/h5pp/actions/workflows/ubuntu26.yml/badge.svg?branch=v2)](https://github.com/DavidAce/h5pp/actions/workflows/ubuntu26.yml)
[![Windows 2025](https://github.com/DavidAce/h5pp/actions/workflows/windows2025.yml/badge.svg?branch=v2)](https://github.com/DavidAce/h5pp/actions/workflows/windows2025.yml)
[![macOS 26](https://github.com/DavidAce/h5pp/actions/workflows/macos26.yml/badge.svg?branch=v2)](https://github.com/DavidAce/h5pp/actions/workflows/macos26.yml)
[![Documentation Status](https://readthedocs.org/projects/h5pp/badge/?version=latest)](https://h5pp.readthedocs.io/en/latest/?badge=latest)
[![Conan](https://img.shields.io/badge/Install%20with-conan-green)](https://conan.io/center/h5pp)
[![codecov](https://codecov.io/gh/davidace/h5pp/branch/v2/graph/badge.svg)](https://codecov.io/gh/davidace/h5pp)

---

# h5pp

`h5pp` is a high-level C++20 interface for the [HDF5](https://www.hdfgroup.org/) C library. With simplicity in
mind, `h5pp` lets users store common C++ data types into portable binary [HDF5](https://www.hdfgroup.org/) files.

[Latest release](https://github.com/DavidAce/h5pp/releases)

[Documentation](https://h5pp.readthedocs.io)

Go to [examples](https://github.com/DavidAce/h5pp/tree/v2/examples) to learn how to use `h5pp`.

Go to [quickstart](https://github.com/DavidAce/h5pp/tree/v2/quickstart) to see ways of installing `h5pp`.

---

## Table of Contents

* [Introduction](#introduction)
* [Features](#features)
* [Examples](#examples)
* [Migration](#moving-from-h5pp-v1-to-v2)
* [Get h5pp](#get-h5pp)
* [Requirements](#requirements)
* [Install](#install)

## Introduction

[HDF5](https://www.hdfgroup.org/) is a portable file format for storing large datasets efficiently. HDF5 has
official [low-level APIs for C and Fortran](https://portal.hdfgroup.org/display/HDF5/Core+Library) with wrappers
for C++ and Java, and third-party bindings for Python, Julia, Matlab and many other languages. This makes HDF5 a
great tool for handling data in a collaborative setting.

Although well documented, the low-level C API is vast and using it directly can be challenging. This was the motivation
for developing `h5pp`.

### Goals

`h5pp` is a high-level C++20 interface for the HDF5 C library which aims to be simple to use:

* Read and write common C++ types in a single line of code.
* Meaningful logs and error messages.
* No prior knowledge of HDF5 is required.
* Simple access to HDF5 features like tables, compression, chunking and hyperslabs.
* Simple installation with opt-in automatic installation of dependencies.
* Simple documentation.

## Features

* Header-only C++20 library.
* High-level front-end to the C API of the HDF5 library.
* Type support:
    * all numeric types: `(u)int#_t`, `float`, `double`, `long double`.
    * **`std::complex<>`** with any of the types above.
    * Optional 128-bit floating-point and complex types: `h5pp::fp128` and `h5pp::cx128`
      ([configuration](docs/source/installation.md#128-bit-floating-point-options)).
    * CUDA-style POD-structs with `x,y` or `x,y,z` members as atomic type, such as `float3` or `double2`. These work
      with any of the types above. In `h5pp` these go by the name `Scalar2<>` and `Scalar3<>`.
    * Contiguous containers with a `.data()` member, such as `std::vector<>`.
    * Raw C-style arrays or pointer to buffer + dimensions.
    * [**Eigen**](http://eigen.tuxfamily.org) types such as `Eigen::Matrix<>`, `Eigen::Array<>` and `Eigen::Tensor<>`,
      with automatic conversion to/from row-major storage
    * Text types `std::string`, `char` arrays, and `std::vector<std::string>`.
    * Structs as HDF5 Compound types
      ([example](https://github.com/DavidAce/h5pp/blob/v2/examples/example-04a-compound-datatype-scalars.cpp))
    * Structs as HDF5 Tables (with user-defined compound HDF5 types for entries)
    * Ragged "variable-length" data in HDF5 Table columns using `h5pp::varr_t<>` and `h5pp::vstr_t`.
* Modern CMake installation of `h5pp` and (opt-in) installation of dependencies.
* Multi-platform: Linux, Windows, macOS. (Developed under Linux).

## Examples

### Write a `std::vector`

```c++
    #include <h5pp/h5pp.h>
    int main() {
        std::vector<double> v = {1.0, 2.0, 3.0};      // Define some data
        h5pp::File file("somePath/someFile.h5");      // Create a file
        file.dataset("myStdVector").write(v);         // Write the vector to a dataset
    }
```

### Read a `std::vector`

```c++
    #include <h5pp/h5pp.h>
    int main() {
        h5pp::File file("somePath/someFile.h5", h5pp::FileAccess::READONLY);    // Open an existing file
        auto v = file.dataset("myStdVector").read<std::vector<double>>();       // Read the vector from the dataset
    }
```

Find more examples in the [examples directory](https://github.com/DavidAce/h5pp/tree/v2/examples).

## Moving from h5pp v1 to v2

The v1 API has moved into the `h5pp::v1` namespace:

```c++
    #include <h5pp/v1/h5pp.h>
    ...
    h5pp::v1::File file("file.h5");
```

For the v2 API, use:

```c++
    #include <h5pp/h5pp.h>
    ...
    h5pp::File file("file.h5");
```

To avoid breaking too much existing code, some of the most common v1 API calls remain available in v2 but will emit a
deprecation notice during compilation. For example, the following code works in v2 (but should be updated promptly):

```c++
    #include <h5pp/h5pp.h>
    ...
    h5pp::File file("somePath/someFile.h5", h5pp::FileAccess::READWRITE); // Open or create a file
    std::vector<double> v = {1.0, 2.0, 3.0};

    file.writeDataset(v, "myStdVector");                                 // working (but deprecated) v1 API call
    auto w = file.readDataset<std::vector<double>>("myStdVector");       // working (but deprecated) v1 API call

    file.writeAttribute("m/s", "myStdVector", "units");                  // working (but deprecated) v1 API call
    auto unit = file.readAttribute<std::string>("myStdVector", "units"); // working (but deprecated) v1 API call
```

The equivalent v2 API calls are:

```c++
    #include <h5pp/h5pp.h>
    ...
    h5pp::File file("somePath/someFile.h5", h5pp::FileAccess::READWRITE);
    std::vector<double> v = {1.0, 2.0, 3.0};

    file.dataset("myStdVector").write(v);
    auto w = file.dataset("myStdVector").read<std::vector<double>>();

    file.dataset("myStdVector").attribute("units").write("m/s");
    auto unit = file.dataset("myStdVector").attribute("units").read<std::string>();
```

## Get h5pp

There are currently 2 ways to obtain `h5pp`:

* From [conan-center](https://conan.io/center/h5pp).
* From [GitHub](https://github.com/DavidAce/h5pp).

## Requirements

* C++20 capable compiler
* CMake version >= 3.26
* [**HDF5**](https://support.hdfgroup.org/HDF5/) library. Tested with HDF5 1.10.10 and newer, including HDF5 2.x.

### Optional dependencies

* [**Eigen**](http://eigen.tuxfamily.org) >= 3.4.0: Store Eigen containers. Enable with `#define H5PP_USE_EIGEN3`.
* [**spdlog**](https://github.com/gabime/spdlog) >= 1.12.0: Logging library. Enable with `#define H5PP_USE_SPDLOG`.
* [**fmt**](https://github.com/fmtlib/fmt) >= 9.1.0: String formatting. Enable with `#define H5PP_USE_FMT`.

**NOTE:** Logging works the same with or without [Spdlog](https://github.com/gabime/spdlog) enabled. When Spdlog is *
not* found, a hand-crafted logger is used in its place to give identical output but without any performance
considerations (implemented with STL lists, strings and streams).

The providers select newer releases than these minimums. In particular, the
CMake and Conan providers select Eigen 5.0.1; an existing Eigen 3.4.0 installation
can be used without either provider. The CMake provider builds HDF5 2.3.0;
the Conan recipe accepts HDF5 versions in `[>=1.10.0 <2.4]`. See the
[installation guide](docs/source/installation.md#requirements) for the full version list.

### 128-bit floating-point support

Choose at most one option when configuring with CMake:

* `-DH5PP_USE_QUADMATH=ON`: GCC's `__float128` and `__complex128` with libquadmath. Requires C++20.
* `-DH5PP_USE_FLOAT128=ON`: `std::float128_t` and `std::complex<std::float128_t>`. Requires C++23 and
  a compiler and standard library that provide these types.

Both options provide `h5pp::fp128` and `h5pp::cx128`. They are off by default.
Without CMake, define the corresponding preprocessor macro and supply any required libraries.

## Install

Instructions for h5pp **2.0.0**:

```bash
git clone https://github.com/DavidAce/h5pp.git
cd h5pp
```

### Use a dependency-provider preset

With CMake 3.26 or newer, the bundled CMake provider downloads and builds dependencies:

```bash
cmake --workflow --preset ninja-pkg-cmake
cmake --install build/ninja-pkg-cmake --config Release
```

The CMake provider defaults to installing h5pp and its dependencies under
`build/ninja-pkg-cmake/pkg-install`. Set `CMAKE_INSTALL_PREFIX` when configuring
to choose a different location for both; set `PKG_INSTALL_PREFIX` only if the
dependencies should go elsewhere. Dependencies are installed during configuration;
h5pp is installed by `cmake --install`.
Alternatively, use `ninja-pkg-conan` with Conan >= 2.0.5 on `PATH` to resolve
dependencies with Conan. These presets enable Eigen, fmt, and spdlog. Tests and examples are off by default.
These build presets select Release; the configure presets support
multiple configurations.

### Use dependencies you installed yourself

Without a provider, CMake finds existing dependencies. This preset also enables
Eigen, fmt, and spdlog:

```bash
cmake --workflow --preset ninja
cmake --install build/ninja --config Release
```

Use `CMAKE_PREFIX_PATH` to point to dependencies installed outside standard locations.
The old `H5PP_PACKAGE_MANAGER` settings have been replaced by dependency providers.
For a local Conan package, run `conan create . --build=missing -s:h compiler.cppstd=20`.

### Copy the headers

`h5pp` is header-only. Copy the files under `include` to your project and then add `#include <h5pp/h5pp.h>`.

Read more about linking h5pp to its dependencies [here](docs/source/installation.md#link-from-a-cmake-project)
