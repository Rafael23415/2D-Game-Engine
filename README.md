# 2D Game Engine

A 2D game engine written in C++ with SDL3.

<!-- TODO: add one or two lines about what the engine does today (e.g. window, input, textures, actors) -->

## 1. Clone the Project

Clone the repository from GitHub and enter the project directory:

```bash
git clone https://github.com/Rafael23415/2D-Game-Engine.git
cd 2D-Game-Engine
```

In case of an update in the engine, inside your engine folder, enter this command:

```bash
git pull
```

## 2. Installing Prerequisites (Once per Computer)

> **Important:** If you already installed vcpkg and created the VCPKG_ROOT environment variable, you can jump to topic 3.

### Windows

- **Visual Studio Community**: install the "Desktop Development with C++" workload.
  (If CMake doesn't appear as installed, install it from [cmake.org/download](https://cmake.org/download), choosing "Add CMake to the system PATH" during installation.)
- **Git**: [git-scm.com](https://git-scm.com)

### macOS

```bash
xcode-select --install
brew install cmake pkg-config
```

### 1.1. Check that Git and CMake are installed

```bash
git --version
cmake --version
```

## 3. Install vcpkg (Once per Computer)

### Windows (PowerShell)

```powershell
cd C:\
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
setx VCPKG_ROOT "C:\vcpkg"
```

Close and reopen PowerShell, then check the variable:

```powershell
echo $env:VCPKG_ROOT
```

Expected result: `C:\vcpkg`

### macOS (Terminal)

```bash
cd ~
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
./bootstrap-vcpkg.sh
echo 'export VCPKG_ROOT="$HOME/vcpkg"' >> ~/.zshrc
```

Close and reopen Terminal, then check the variable:

```bash
echo $VCPKG_ROOT
```

Expected result: `/Users/<you>/vcpkg`

## 4. Generate the Project and Build

### Windows

Open a terminal in the project's root directory and run:

```bash
cmake --preset default
```

### macOS

```bash
cmake --preset xcode
```

**Commands information**

- `cmake --preset default` generates the project, being located inside the created 'build' folder, under the name of Engineering2D.slnx.

> **Note:** the first time you generate the project, vcpkg downloads and compiles SDL3, glad and glm. This can take several minutes.

## 5. Run

The build copies the `assets/` folder next to the executable, and the game loads its images with relative paths such as `assets/LonerA.bmp`. Run the executable from its own folder so those paths are found.

### Windows (PowerShell)

```powershell
cmake --build --preset debug

cd build\Debug
.\Engineering2D.exe
```

### macOS (Terminal)

```bash
cmake --build build-xcode

cd build-xcode/Debug/
./Engineering2D
```
**Commands information**

- `cmake --build build` builds the executable.

You should see a window with a dark green background.
