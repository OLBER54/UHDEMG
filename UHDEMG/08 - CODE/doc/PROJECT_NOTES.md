# UHDEMG C++ app project notes

## Purpose

Build a C++ application to acquire multichannel EMG and save the measurements
for offline analysis. The user is rebuilding the app personally to understand
the supplied C++ API and test each step.

## Folder layout

Paths are relative to `UHDEMG/08 - CODE`.

| Folder | Intended use |
| --- | --- |
| `src/` | Application source |
| `lib/` | Application library implementation. Currently also holds the supplied `okFrontPanel.lib` import library. |
| `include/` | Public library headers |
| `tests/` | Small, independently runnable tests. CppUnit is an option in the template. |
| `doc/` | Working rules, project notes, and documentation |

## 2026-11-26 — Starting point

- The user created the five folders above. The supplied Intan API sources and
  headers, example `main.cpp`, `README.txt`, and `CMakeLists.txt` currently sit
  at the app root. The example README points to the comments in `main.cpp` for
  a walkthrough.
- The root also contains `ConfigRHDController_7310.bit` for the XEM7310,
  `okFrontPanel.h`, `okFrontPanel.dll`, and the MATLAB reader `readbin.m`.
- Created the two tracking documents. Verification for this entry was a folder
  inspection. Build, software-test, and hardware results for this new folder
  have yet to be recorded.

## 2026-11-26 — Example relocated

- The user moved the supplied example to `examples/example_main.cpp`. Its
  SHA-256 hash matches `main.cpp` in `Code/Rhythm_USB3_7310_API_Release_230822`.

## 2026-11-26 - C++ development environment

- The user installed Visual Studio Community 2026 with MSVC and configured
  the VS Code C/C++ extension. The missing `iostream` diagnostic disappeared.
- The user's x64 Native Tools Command Prompt screenshot confirms MSVC
  19.52.37029 for x64, with Visual Studio 2026 version 18.12.1.
- `src/main.cpp` contains a Hello World program. No build has been verified yet.
  The ordinary PowerShell session did not recognize `cl`; the developer
  command prompt did.
- VS Code's integrated Command Prompt works after running
  `call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat"`.
  The user verified both MSVC and CMake 4.3.1-msvc1 in that terminal.
  PowerShell blocked the developer shell script under its execution policy.
- The user updated `CMakeLists.txt` to build only `src/main.cpp` into
  `UHDEMG.exe` using C++14 for the first test. The file contents were checked.

## 2026-11-26 - First build and execution

- The user successfully built the minimal C++14 Hello World application.
- Their screenshot confirms `.\build\Debug\UHDEMG.exe` prints
  `Hello World!` from the original VS Code PowerShell terminal.
- MSVC and CMake were verified in the initialized CMD terminal. Running
  the compiled executable in ordinary PowerShell does not require that
  development environment. Intan integration and hardware tests are pending.

## 2026-11-26 - Qt installation

- The user installed Qt 6.12.1 for MSVC 2022 x64 at
  `C:\Qt\6.12.1\msvc2022_64`, replacing the MinGW package.
- The user's screenshot confirms `bin/qmake.exe -version` reports Qt 6.12.1.
  The first Qt Widgets build and GUI execution are still pending.
- Official references: https://doc.qt.io/qt-6/widgets-getting-started.html and
  https://doc.qt.io/qt-6/cmake-get-started.html.

## 2026-11-26 - First Qt window

- The user confirmed the Qt Widgets build and launch worked. The current
  `src/main.cpp` creates a QApplication and displays a QWidget titled UHDEMG
  with an initial size of 1280 by 720. CMake now uses C++17 and Qt6::Widgets.
- IntelliSense was configured to search the Qt include directory recursively
  and use C++17. The user confirmed the missing-header diagnostics were fixed.
- From the project root in initialized CMD:

  ```cmd
  cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.12.1/msvc2022_64"
  cmake --build build --config Debug
  set "PATH=C:\Qt\6.12.1\msvc2022_64\bin;%PATH%"
  .\build\Debug\UHDEMG.exe
  ```

## 2026-11-26 - MainWindow class

- The user separated window implementation into `src/mainwindow.cpp` and
  its declaration into `include/mainwindow.h`. MainWindow inherits QMainWindow.
- The constructor sets the initial dimensions and translated title. The
  entry point creates QApplication and MainWindow, shows the window, and
  starts the event loop.
- CMake includes both source files and the include directory. Source and
  CMake contents were checked; the user confirmed the build and launch worked.

## 2026-11-26 - Menu structure

- The user confirmed the six top-level menus work. Current source order:
  File, FPGA, Mode, Acquisition, View, Help.
- File contains Configuration and Inventory, each with New file, Open file,
  and Save file actions. Mode has exclusive Normal (0), Demo (1), and Debug
  (2) actions connected to setMode; startup selects Normal. These details
  were checked in source; the latest action behavior has not been tested here.
- Requested next feature: Configuration actions display the old Python
  Information form. New displays blank fields, Open selects a .txt file
  from data/config and populates the form, and Save prompts for a filename
  and writes there. The old information.py uses UTF-8 key=value files.
  Proposed implementation in stages: separate ConfigurationPage widget,
  New action, then Open and Save with validation and error handling.
  New file is now implemented and the user confirmed the form appears.
  `ConfigurationPage` is declared in include/configurationpage.h and defined
  in src/configurationpage.cpp using QFormLayout and six input widgets.
  MainWindow connects New file to setCentralWidget(new ConfigurationPage(this)).
  CMake lists the new source. Moving it from lib/cpp to src and explicitly
  reconfiguring CMake resolved missing-source and missing-main linker errors.
  Open file now uses QFileDialog and ConfigurationPage::loadFile to parse
  the old key=value format and populate the fields. A missing declaration
  in configurationpage.h caused compilation errors; the user added it and
  confirmed Open works.
- Save uses ConfigurationPage::saveFile with QSaveFile and writes the six
  fields in key=value format. MainWindow checks the current central widget
  with dynamic_cast, requests a filename through QFileDialog, defaults to
  the txt extension and checks the destination directory. The user confirmed
  Save works. The New, Open and Save actions have now been tested by the user.
  Input validation equivalent to the old Python form is still pending.

## Open decisions

- Continue Qt Widgets learning exercises before integrating the Intan and
  FrontPanel libraries.
- Confirm the offline algorithms' input requirements before choosing a
  recording format. Preserve the acquired samples separately from any processing
  used for display.
