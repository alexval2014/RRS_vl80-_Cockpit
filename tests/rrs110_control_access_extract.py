# Extract actual production methods and compile against pinned upstream container.
import pathlib
p = pathlib.Path("vl80s/src/vl80s-step-controls.cpp").read_text(encoding="utf-8")
a = p.index("float VL80s::controlValue(")
b = p.index("void VL80s::stepControls(", a)
pathlib.Path("tests/generated_control_access.inc").write_text(p[a:b], encoding="utf-8")
