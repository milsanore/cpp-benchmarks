# C++ Performance Benchmarks
C++ performance benchmarks, covering a wide range of tools and patterns for high-frequency trading.

Benchmarks run nightly in a github action, results are posted to InfluxDB on the cloud.

NB: this app uses the [milss/tradercppbuild](https://github.com/milsanore/trader.cpp/pkgs/container/tradercppbuild) image for running the pipeline.

NB: this app uses `make` as a recipe book, but it's not essential:
<img src="docs/make-menu.png" alt="trader.cpp" width="800" />

## Layout
Benchmarks are located in `benchmarks/`, grouped by subdirectories.

## Help
`make`

## Build Requirements
- C++ (gcc, tested with >= 13)
- `python3`, `python3.8-venv`, pip
- Conan (tested with >= 2)
- CMake (tested with >= 4)
- `ninja`

## Dev Requirements
- `make` (convenience)
- `gdb`
- `clang-tidy`
- `clang-format`

## Run Benchmarks
`make bench`

## Debug
- vscode
  - app and test debug profiles are pre-configured in the following files:
    - `.vscode/launch.json`
    - `.vscode/tasks.json`
- intellij (clion)
  - enable the `debug` CMake profile
