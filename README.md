# Webcode — Nebula Studio
Native C++17 / Qt 6 desktop web IDE for Windows.

## Implemented
- HTML, CSS, JavaScript, JSON, PHP, XML, SVG and text editing tabs.
- Syntax highlighting, line numbers, current-line highlight, indentation and Ctrl+Space keyword/tag completion.
- Project/file tree, multiple tabs, open/create/save/save all and unsaved-change prompts.
- Embedded Chromium preview with local file resource access, refresh and zoom.
- JavaScript console output, warnings and errors from preview.
- Find, replace, go to line, undo/redo.
- Bundled Node.js execution; optional PHP CLI execution if separately installed and available in PATH.
- Nebula dark interface and Windows installer pipeline.

## Runtime limitations
Node.js 22 is bundled with the Windows installer and works offline. PHP remains an external runtime: install PHP CLI and add it to PATH to run PHP files. PHP source editing/highlighting works without PHP. Completion is lightweight local keyword/tag completion, not a full language-server IntelliSense engine.

## Build
Install Qt 6 Widgets and WebEngineWidgets, CMake 3.21+, and a C++17 compiler:
```powershell
cmake -S . -B build -DCMAKE_PREFIX_PATH="<Qt-install-prefix>" -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
```
GitHub Actions builds a Windows x64 installer on pushes to main. Download the Webcode-Windows-Installer artifact from a successful Actions run.
