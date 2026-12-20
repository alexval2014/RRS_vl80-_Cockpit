# RRS110-01.5 — CMake and packaging audit
Target RRS v1.10.0-devel 894087875ce9277236f5fa391154b148a6758da1; EP1M 471ff31e087970f61b6f76b828763c627ea53248; VL80S c343fc0beb22d7a49f42f76ad9085277b3d67b57.

| Area | Evidence | Migration decision |
|---|---|---|
| CMake | root 3.23 vs upstream and EP1M 3.29 | align in 05; C++17, extensions OFF |
| SDK | EP1M find_package(RRS), VL80S individual packages | use umbrella package, verify exact pinned SDK provenance |
| network | upstream network/CMakeLists has no install/export; absent RRS_SDK_COMPONENTS | isolate optional probe from addon SDK build |
| Source mode | ten upstream targets built in baseline | retain pinned source mode; do not treat as installed ABI proof |
| vl80-equipment | STATIC, PIC, public device/core | preserve; verify transitive dependencies |
| vl80s | MODULE, vehicle/core/equipment; optional KLUB | retain module type pending loader tests; explicit dependency audit |
| IOController | MODULE, io-controller/device/core | baseline link PASS |
| Joint | MODULE, vehicle/core | baseline link PASS |
| KLUB | static core + shared display, Qt Gui Widgets OpenGL, display/CfgReader/device/core | separate ON build required |
| Output | modules/vl80; PREFIX empty; Windows runtime output not set for three main modules | verify multi-config output and install staging |
| Config | install entire cfg tree | inspect staged manifest, avoid overwrite of unrelated simulator resources |
| RPATH | upstream root sets Linux ORIGIN/../lib; source subset bypasses root | verify actual loader paths, no blind copying of executable RPATH to nested modules |
| Qt | compatibility shim for <6.5; baseline Qt6.4.2 | test target Qt toolchain; do not remove shim without evidence |

Baseline run 50625122095 configure PASS, equipment/IOController/Joint/probe link PASS, model compile FAIL (48 diagnostics); KLUB OFF. Windows, Debian13, installed SDK and runtime NOT_RUN. No build changes in this audit. G1 static inventory complete; G0 remains OPEN. Stage 02.1 may proceed independently; full acceptance not granted. Sources: root and module CMakeLists in pinned repositories, docs/RRS110_UPSTREAM_BUILD_BASELINE.md and RRS110_SDK_AUDIT.md.
