# Webcode

Webcode is a native desktop code editor inspired by the WebCode Android workflow: write web code, run it, and inspect the result inside the same application.

## First milestone

- Native C++ desktop application built with Qt 6.
- Dark Nebula-inspired interface.
- HTML/CSS/JavaScript editing with syntax highlighting.
- Embedded browser preview using Qt WebEngine.
- Run/refresh preview without leaving the editor.
- Open and save local HTML files.
- Split editor/preview layout.

## Requirements

- CMake 3.21+
- C++17 compiler
- Qt 6 modules: Widgets, WebEngineWidgets

## Build

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="<path-to-Qt-6>"
cmake --build build --config Release
```

Run the generated Webcode executable from the build output.

## Roadmap

1. Core editor and embedded HTML preview.
2. Project/file explorer, tabs, and multiple-file HTML/CSS/JS projects.
3. Console and JavaScript error reporting.
4. Code completion, formatting, search/replace, and themes.
5. Portable Windows package and Linux builds.

Webcode is designed to work offline. Runtime dependencies and Qt WebEngine deployment will be bundled in release packages.

## Install on Windows

Every push to `main` and every manual workflow run builds a Windows x64 installer.
Open the repository's **Actions** tab, select **Build and Package Webcode**, and download the `Webcode-Windows-Installer` artifact from a successful run. Launch `Webcode-Setup-0.1.0.exe` and follow the setup wizard. The installer includes the Qt and Qt WebEngine runtime files, so Qt does not need to be installed separately.

The first release targets 64-bit Windows. Linux packaging will be added separately.
