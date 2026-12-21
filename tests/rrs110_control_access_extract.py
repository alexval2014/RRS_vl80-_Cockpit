# Extract actual production methods and compile against pinned upstream container.
import pathlib
p = pathlib.Path("vl80s/src/vl80s-step-controls.cpp").read_text(encoding="utf-8")
a = p.index("float VL80s::controlValue(")
b = p.index("void VL80s::stepControls(", a)
pathlib.Path("tests/generated_control_access.inc").write_text(p[a:b], encoding="utf-8")

from source_contract import read_contract, load_profile, check_profile
c = read_contract()
pathlib.Path("tests/generated_native_guard.inc").write_text(c["preflight"], encoding="utf-8")
profiles = [check_profile(*load_profile(n), c["required"], c["common_required"]) for n in ("vl80s", "vl80s-inactive")]
assert len(set(c["required"])) == 60
pathlib.Path("tests/generated_native_profiles.inc").write_text("const std::vector<std::vector<int>> profiles = {" + ",".join("{" + ",".join(map(str, sorted(p["cab_inputs"]))) + "}" for p in profiles) + "};", encoding="utf-8")

assert sorted(c["common_required"]) == list(range(141, 147)) + list(range(149, 155)) + [164, 165, 188, 189, 190, 191, 192, 193]
pathlib.Path("tests/generated_native_profiles.inc").open("a", encoding="utf-8").write(
    "const std::vector<int> common_ids = {" + ",".join(map(str, sorted(profiles[0]["common_inputs"]))) + "};\n")
# Выполняем реальный фрагмент начальной установки BP/FL/BC/IL после формирования состава.
init = pathlib.Path("vl80s/src/vl80s-init-brake-devices.cpp").read_text(encoding="utf-8")
start = init.index("    const bool il_bwd_linked")
end = init.rfind("}")
pathlib.Path("tests/generated_anglecock_init.inc").write_text(init[start:end], encoding="utf-8")

# Расцепные рычаги: реальный шаг с порядком force → command → step → coupling.
coupling = pathlib.Path("vl80s/src/vl80s-step-couplings.cpp").read_text(encoding="utf-8")
start = coupling.index("void VL80s::stepCouplings(")
pathlib.Path("tests/generated_coupling_step.inc").write_text(coupling[start:], encoding="utf-8")

# Compile actual SME connector methods with a minimal Device boundary.
sme = pathlib.Path("vl80-equipment/src/vl80-sme-connector.cpp").read_text(encoding="utf-8")
start = sme.index("VL80SME::VL80SME(")
pathlib.Path("tests/generated_sme_connector.inc").write_text(sme[start:], encoding="utf-8")
header = pathlib.Path("vl80-equipment/include/vl80-sme-connector.h").read_text(encoding="utf-8")
assert header.count('#include    "legacy-key-device.h"') == 1
pathlib.Path("tests/generated_sme_header.inc").write_text(header.replace('#include    "legacy-key-device.h"', ''), encoding="utf-8")
step = pathlib.Path("vl80s/src/vl80s-step-sme.cpp").read_text(encoding="utf-8")
start = step.index("    sme_fwd->setControl(nullptr);")
end = step.index("    sme_bwd->step(t, dt);", start) + len("    sme_bwd->step(t, dt);")
pathlib.Path("tests/generated_sme_routing.inc").write_text(step[start:end], encoding="utf-8")

# Actual early KM84 inhibit routing; actuator boundary is substituted.
start = p.index("    // КМ-84: запрет СМЕ")
end = p.index("    // ЭПК-150", start)
pathlib.Path("tests/generated_km84_routing.inc").write_text(p[start:end], encoding="utf-8")
