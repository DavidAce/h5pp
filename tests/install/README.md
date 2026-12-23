# HDF5 discovery tests

Reuse an installation made with the CMake provider. These tests build only
the consumer. The config presets expect the provider's HDF5 2.3.0 package
with both static and shared C and HL targets.

From the repository root, choose a preset and run the installed consumer.

```bash
export CMAKE_PREFIX_PATH="$PWD/build/ninja-pkg-cmake/pkg-install"
cd tests/install/find-package
preset=config-static
cmake --preset "$preset"
cmake --build "build/$preset" --config Debug --target install
ctest --test-dir "build/$preset" -C Debug --output-on-failure
```

Each preset has a separate build directory and install prefix.

| Preset | What it checks |
| --- | --- |
| `config-static` | HDF5 config mode selects static libraries and h5pp links static targets |
| `config-shared` | HDF5 config mode selects shared libraries and h5pp links shared targets |
| `module` | CMake's FindHDF5 runs and may consult HDF5's package config |
| `module-only` | FindHDF5 runs with package config lookup disabled |
| `parent-first` | The parent finds static HDF5 before loading installed h5pp |

For the source-tree consumer, run the following from the repository root
with the same `CMAKE_PREFIX_PATH`. Change `ON` to `OFF` for
`CMAKE_FIND_PACKAGE_PREFER_CONFIG` and use a separate build directory to
exercise module-first discovery.

```bash
cmake -S tests/install/add-subdirectory -B build/parent-config \
    -DH5PP_TEST_FIND_HDF5_FIRST=ON -DCMAKE_FIND_PACKAGE_PREFER_CONFIG=ON
cmake --build build/parent-config --config Debug
ctest --test-dir build/parent-config -C Debug --output-on-failure
```
