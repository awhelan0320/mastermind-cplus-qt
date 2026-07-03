# Build Instructions

This document describes how to build the application using Python, Conan, CMake, and Make.

## Prerequisites

Ensure the following tools are installed:

- Python 3
- pip
- CMake
- GNU Make
- A C++ compiler (GCC or Clang)

## 1. Create and Activate a Python Virtual Environment

Create a virtual environment:

```bash
python3 -m venv venv
```

Activate the virtual environment:

```bash
source ./venv/bin/activate
```

## 2. Install Conan

Install the latest Conan package manager:

```bash
pip install conan
```

To upgrade an existing installation:

```bash
pip install --upgrade conan
```

For additional installation information, see the Conan documentation:

https://docs.conan.io/2/installation.html

## 3. Create a Conan Profile

Before using Conan for the first time, detect your system configuration and create a default profile:

```bash
conan profile detect
```

## 4. Install Project Dependencies

From the project root directory, install all required dependencies:

```bash
conan install . \
    -c tools.build:jobs=4 \
    --output-folder=build \
    --build=missing
```

This command:

- Creates the `build/` directory if necessary.
- Downloads required dependencies.
- Builds any missing packages.
- Generates the Conan toolchain file used by CMake.

## 5. Configure the Project

Change to the build directory:

```bash
cd build
```

Configure the project with CMake:

```bash
cmake .. \
    -DCMAKE_TOOLCHAIN_FILE=conan_toolchain.cmake \
    -DCMAKE_BUILD_TYPE=Release
```

## 6. Build the Application

Compile the project using four parallel jobs:

```bash
make -j4
```

Alternatively, to use the default number of jobs:

```bash
make -j
```

## Complete Build Sequence

```bash
python3 -m venv venv
source ./venv/bin/activate

pip install conan
pip install --upgrade conan

conan profile detect

conan install . \
    -c tools.build:jobs=4 \
    --output-folder=build \
    --build=missing

cd build

cmake .. \
    -DCMAKE_TOOLCHAIN_FILE=conan_toolchain.cmake \
    -DCMAKE_BUILD_TYPE=Release

make -j4
```

## Troubleshooting

- Ensure your virtual environment is activated before running any `pip` or `conan` commands.
- If Conan reports that no profile exists, run:

  ```bash
  conan profile detect
  ```

- If dependencies fail to build, verify that your C++ compiler and CMake installation are correctly configured.
- If you encounter package resolution issues, try updating Conan:

  ```bash
  pip install --upgrade conan
  ```