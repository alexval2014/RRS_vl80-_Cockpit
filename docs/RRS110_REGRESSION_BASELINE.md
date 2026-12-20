# RRS110-00.3 — regression baseline

## RRS110-00.3 — PASS (standalone baseline)

CI [50624890393](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50624890393), job 156210528838, tested SHA ecebd1fcccce0180de555de0259f3be0e3cba3c9. CTest 5/5, additional C++ 5/5. Qt 6.4.2, GCC 13.3.0, CMake 3.31.6, Python 3.12.3, Ubuntu 24.04. RT substitution characterization retains known startup defect. Artifact 17365945975. [Report](docs/RRS110_REGRESSION_BASELINE.md). Next 00.4: baseline build with pinned upstream v1.10.0-devel 894087875ce9277236f5fa391154b148a6758da1. G0 OPEN, SDK ABI/runtime NOT_RUN.

| Test | Result |
|---|---|
| vl80_sme_transport_behavior | PASS |
| vl80_project_contracts | PASS |
| vl80_python_wire_codec | PASS |
| vl80_native_behavior | PASS |
| vl80_qt_wire_behavior | PASS |
| brake latch | PASS 12 |
| RT substitution characterization | PASS 207; known startup defect retained |
| RT preparation prototype | PASS 70 |
| RT shadow adapter | PASS 46 |
| RT shadow cycle | PASS 14 |

No skipped CTest tests. Configure/build standalone PASS. Existing wire vectors characterize old implementation, not new upstream compatibility. Full model build, actual SDK ABI, live TCP, physical behavior NOT_RUN. No production code changes.
