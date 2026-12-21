"""Данные XML и связи исходников; это не запуск загрузчика Vehicle."""
import copy
from pathlib import Path
import re
import sys
import unittest
import xml.etree.ElementTree as ET

sys.path.insert(0, str(Path(__file__).resolve().parent))
from source_contract import (PROJECT, TD_WRITE, check_profile, code_only,
                             load_profile, read_contract)


class ProjectContractTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.contract = read_contract()

    def test_cab_zero_and_required_control_187(self):
        self.assertEqual(self.contract["cab"], 0)
        self.assertEqual(self.contract["ids"]["CTRL_BRAKE_FORCE_SELECTOR"], 187)
        self.assertEqual(len(self.contract["required"]), 60)
        self.assertEqual(len(set(self.contract["required"])), 60)
        self.assertIn(187, self.contract["required"])

    def test_both_referenced_profiles_have_two_slots_and_complete_cab_map(self):
        for name in ("vl80s", "vl80s-inactive"):
            with self.subTest(profile=name):
                profile = check_profile(*load_profile(name), self.contract["required"], self.contract["common_required"])
                self.assertEqual(profile["slots"], 2)
                self.assertEqual(set(profile["cab_inputs"]), set(self.contract["required"]))

    def test_common_slot_contract(self):
        for name in ("vl80s", "vl80s-inactive"):
            vehicle, io = load_profile(name)
            self.assertEqual(self.contract["common_required"], list(range(141, 147)) + [188, 190, 191, 164, 165] + list(range(149, 155)) + [189, 192, 193])
            self.assertEqual(check_profile(vehicle, io, self.contract["required"], self.contract["common_required"])["common_inputs"], {**{id: 0.0 for id in (*range(141, 147), 188, 190, 191)}, **{id: 1.0 for id in (164, 165, *range(149, 155), 189, 192, 193)}})
            for id, key in ((141, "KEY_F2"), (142, "KEY_F3"), (143, "KEY_F6"), (144, "KEY_F7"), (145, "KEY_F10"), (146, "KEY_F11"), (188, "KEY_9"), (190, "KEY_Backslash"), (191, "KEY_Period")):
                with self.subTest(profile=name, control_id=id):
                    cock = next(n for n in io.findall("Control") if n.findtext("ID") == str(id))
                    self.assertEqual(cock.findtext("Type"), "Toggle")
                    self.assertEqual(cock.findtext("KeyName"), key)
                    self.assertEqual(cock.findtext("KeyModOnName"), "Shift")
                    self.assertEqual(cock.findtext("KeyModOffName"), "Ctrl")
                    self.assertEqual(sum(n.findtext("KeyName") == key for n in io.findall("Control")), 1)
                    bad = copy.deepcopy(io)
                    node = next(n for n in bad.findall("Control") if n.findtext("ID") == str(id))
                    bad.remove(node)
                    with self.assertRaisesRegex(ValueError, "common controls"):
                        check_profile(vehicle, bad, self.contract["required"], self.contract["common_required"])
                    bad.append(node)
                    node.find("value").text = "nan"
                    with self.assertRaisesRegex(ValueError, "non-finite common"):
                        check_profile(vehicle, bad, self.contract["required"], self.contract["common_required"])
                    node.find("value").text = "1"
                    ET.SubElement(node, "value1").text = "1"
                    with self.assertRaisesRegex(ValueError, "both slots"):
                        check_profile(vehicle, bad, self.contract["required"], self.contract["common_required"])

    def test_operating_rod_profile_and_routing(self):
        for name in ("vl80s", "vl80s-inactive"):
            vehicle, io = load_profile(name)
            for id, key in ((164, "KEY_X"), (165, "KEY_C")):
                node = next(n for n in io.findall("Control") if n.findtext("ID") == str(id))
                for field, value in (("Type", "Switcher"), ("NumPositions", "3"),
                                     ("MinValue", "0"), ("MaxValue", "2"), ("value", "1.0"),
                                     ("SpringReturnLow", "0"), ("SpringReturnHigh", "2"),
                                     ("KeyNameInc", key), ("KeyNameDec", key),
                                     ("KeyModIncName", "Shift"), ("KeyModDecName", "Ctrl")):
                    self.assertEqual(node.findtext(field), value)
                self.assertIsNone(node.find("value1"))
                for other in io.findall("Control"):
                    if other is not node:
                        for f in ("KeyName", "KeyNameInc", "KeyNameDec"):
                            self.assertNotEqual(other.findtext(f), key)
                bad = copy.deepcopy(io)
                bad.remove(next(n for n in bad.findall("Control") if n.findtext("ID") == str(id)))
                with self.assertRaisesRegex(ValueError, "common controls"):
                    check_profile(vehicle, bad, self.contract["required"], self.contract["common_required"])
            self.assertFalse(any(n.findtext("ID") in ("166", "167") for n in io.findall("Control")))
        step = (PROJECT / "vl80s/src/vl80s-step-couplings.cpp").read_text(encoding="utf-8")
        for end, name in (("fwd", "FWD"), ("bwd", "BWD")):
            self.assertIn(f"oper_rod_{end}->setControl(nullptr);", step)
            self.assertIn(f"oper_rod_{end}->setExternalState(operatingRodCommand(CTRL_OPER_ROD_{name}));", step)
        self.assertNotIn("pressed_keys", step)
        self.assertNotIn("CTRL_OPER_ROD_FIX", step)

    def test_hose_profile_and_routing(self):
        mapping = ((149, "KEY_F1", "BP_FWD"), (150, "KEY_F4", "BP_BWD"), (151, "KEY_F5", "FL_FWD"), (152, "KEY_F8", "FL_BWD"), (153, "KEY_F9", "BC_FWD"), (154, "KEY_F12", "BC_BWD"), (189, "KEY_0", "IL_BWD"))
        for profile in ("vl80s", "vl80s-inactive"):
            vehicle, io = load_profile(profile)
            for id, key, name in mapping:
                self.assertEqual(self.contract["ids"]["CTRL_HOSE_" + name], id)
                node = next(n for n in io.findall("Control") if n.findtext("ID") == str(id))
                for field, value in (("Type", "Switcher"), ("NumPositions", "3"),
                                     ("MinValue", "0"), ("MaxValue", "2"), ("value", "1.0"),
                                     ("SpringReturnLow", "0"), ("SpringReturnHigh", "2"),
                                     ("KeyNameInc", key), ("KeyNameDec", key),
                                     ("KeyModIncName", "Shift"), ("KeyModDecName", "Ctrl")):
                    self.assertEqual(node.findtext(field), value)
                self.assertIsNone(node.find("value1"))
                for other in io.findall("Control"):
                    if other is not node:
                        for f in ("KeyName", "KeyNameInc", "KeyNameDec"):
                            self.assertNotEqual(other.findtext(f), key)
                bad = copy.deepcopy(io)
                bad_node = next(n for n in bad.findall("Control") if n.findtext("ID") == str(id))
                bad.remove(bad_node)
                with self.assertRaisesRegex(ValueError, "common controls"):
                    check_profile(vehicle, bad, self.contract["required"], self.contract["common_required"])
                bad.append(bad_node)
                bad_node.find("value").text = "nan"
                with self.assertRaisesRegex(ValueError, "non-finite common"):
                    check_profile(vehicle, bad, self.contract["required"], self.contract["common_required"])
                bad_node.find("value").text = "1"
                ET.SubElement(bad_node, "value1").text = "1"
                with self.assertRaisesRegex(ValueError, "both slots"):
                    check_profile(vehicle, bad, self.contract["required"], self.contract["common_required"])
        controls = (PROJECT / "vl80s/src/vl80s-step-controls.cpp").read_text(encoding="utf-8")
        self.assertIn("initHoseControls();", controls)
        self.assertIn("hose->setControl(nullptr);\n    hose->setExternalState(hoseCommand(id));", controls)
        steps = "\n".join((PROJECT / "vl80s/src" / filename).read_text(encoding="utf-8")
                          for filename in ("vl80s-step-brakes-equipment.cpp",
                                           "vl80s-step-pneumo-supply.cpp",
                                           "vl80s-step-brakes-control.cpp"))
        for id, key, name in mapping:
            hose = "hose_" + name.lower()
            self.assertEqual(steps.count(f"applyHoseControl(CTRL_HOSE_{name}, {hose});\n    {hose}->step(t, dt);"), 1)
            self.assertNotIn(hose + "->setControl(", steps)
        self.assertEqual(steps.count("applyHoseControl("), 7)

    def test_shutoff_equipment_startup_and_single_command_path(self):
        for name, expected in (("vl80s", "0"), ("vl80s-inactive", "1")):
            vehicle, _ = load_profile(name)
            self.assertEqual(vehicle.findtext("Settings/ShutoffValveADBPpos"), expected)
            self.assertEqual(vehicle.findtext("Settings/ShutoffValveADILpos"), expected)
        control = (PROJECT / "vl80s/src/vl80s-step-controls.cpp").read_text(encoding="utf-8")
        self.assertIn("initShutoffControls();", control)
        self.assertIn("applyShutoffControls();", control)
        self.assertIn("apply(CTRL_SHUTOFF_AD_PAIR, shutoff_ad_bp, shutoff_ad_il);", control)
        for file, valves in (("vl80s-step-pneumo-supply.cpp", ("shutoff_pant",)),
                             ("vl80s-step-brakes-equipment.cpp", ("shutoff_ad_bp", "shutoff_ad_il"))):
            source = (PROJECT / "vl80s/src" / file).read_text(encoding="utf-8")
            for valve in valves:
                self.assertEqual(source.count(valve + "->setControl(nullptr);"), 1)
                self.assertNotIn(valve + "->setControl(&pressed_keys", source)

    def test_il_topology_and_single_native_command_path(self):
        header = (PROJECT / "vl80s/include/vl80s.h").read_text(encoding="utf-8")
        init = (PROJECT / "vl80s/src/vl80s-init-brakes-control.cpp").read_text(encoding="utf-8")
        step = (PROJECT / "vl80s/src/vl80s-step-brakes-control.cpp").read_text(encoding="utf-8")
        controls = (PROJECT / "vl80s/src/vl80s-step-controls.cpp").read_text(encoding="utf-8")
        self.assertEqual(self.contract["ids"]["CTRL_ANGLECOCK_IL_BWD"], 188)
        self.assertEqual(init.count("backward_connectors.push_back(hose_il_bwd);"), 1)
        self.assertNotIn("hose_il_fwd", header + init + step)
        self.assertNotIn("anglecock_il_fwd", header + init + step + controls)
        self.assertEqual(step.count("anglecock_il_bwd->setControl(nullptr);"), 1)
        self.assertNotIn("anglecock_il_bwd->setControl(&pressed_keys", step)
        self.assertEqual(controls.count("apply(CTRL_ANGLECOCK_IL_BWD, anglecock_il_bwd);"), 1)
        self.assertIn("applyHoseControl(CTRL_HOSE_IL_BWD, hose_il_bwd);", step)
        self.assertNotIn("hose_il_bwd->setControl(&pressed_keys", step)

    def test_selector_configuration_matches_between_profiles(self):
        profiles = [check_profile(*load_profile(name), self.contract["required"], self.contract["common_required"])
                    for name in ("vl80s", "vl80s-inactive")]
        self.assertEqual(profiles[0]["selector"], profiles[1]["selector"])

    def test_187_missing_from_inactive_profile_is_rejected(self):
        vehicle, io = load_profile("vl80s-inactive")
        io.remove(next(node for node in io.findall("Control") if node.findtext("ID") == "187"))
        with self.assertRaisesRegex(ValueError, "missing value1"):
            check_profile(vehicle, io, self.contract["required"], self.contract["common_required"])

    def test_common_value_cannot_replace_cab_value1(self):
        vehicle, io = load_profile("vl80s-inactive")
        node = next(node for node in io.findall("Control") if node.findtext("ID") == "187")
        node.find("value1").tag = "value"
        with self.assertRaisesRegex(ValueError, "missing value1"):
            check_profile(vehicle, io, self.contract["required"], self.contract["common_required"])

    def test_duplicate_control_id_is_rejected(self):
        vehicle, io = load_profile("vl80s")
        io.append(copy.deepcopy(next(node for node in io.findall("Control") if node.findtext("ID") == "187")))
        with self.assertRaisesRegex(ValueError, "duplicate"):
            check_profile(vehicle, io, self.contract["required"], self.contract["common_required"])

    def test_wrong_cab_count_is_rejected(self):
        for count in ("0", "2"):
            with self.subTest(count=count):
                vehicle, io = load_profile("vl80s")
                io.find("Common/CabinesNum").text = count
                with self.assertRaises(ValueError):
                    check_profile(vehicle, io, self.contract["required"], self.contract["common_required"])

    def test_invalid_selector_parameters_are_rejected(self):
        for field, value in (("Type", "Toggle"), ("value1", "1"),
                             ("NumPositions", "11"), ("MinValue", "-1"),
                             ("MaxValue", "12"), ("ObjectNameCab1", "other")):
            with self.subTest(field=field):
                vehicle, io = load_profile("vl80s")
                node = next(node for node in io.findall("Control") if node.findtext("ID") == "187")
                node.find(field).text = value
                with self.assertRaises(ValueError):
                    check_profile(vehicle, io, self.contract["required"], self.contract["common_required"])

    def test_nonfinite_profile_value_is_rejected(self):
        for text in ("nan", "inf", "-inf"):
            with self.subTest(value=text):
                vehicle, io = load_profile("vl80s")
                io.find("Control/value1").text = text
                with self.assertRaisesRegex(ValueError, "non-finite"):
                    check_profile(vehicle, io, self.contract["required"], self.contract["common_required"])

    def test_single_td_writer_in_production_tree(self):
        writers = []
        for directory in ("vl80s", "vl80-equipment", "vl80-iocontroller", "joint-vl80-sme"):
            for path in (PROJECT / directory).rglob("*"):
                if path.suffix in (".cpp", ".h", ".hpp", ".cc", ".c") and path.is_file():
                    source = code_only(path.read_text(encoding="utf-8"))
                    writers.extend(path.relative_to(PROJECT).as_posix() for _ in TD_WRITE.finditer(source))
        self.assertEqual(writers, ["vl80s/src/vl80s-signals.cpp"])

    def test_comments_do_not_count_as_executable_td_writes(self):
        source = ('/* analogSignal[SIG_LIGHT_TD] = 9; */\n'
                  '// analogSignal[SIG_LIGHT_TD] = 9;\n'
                  'analogSignal[SIG_LIGHT_TD] = 1;\n')
        self.assertEqual(len(list(TD_WRITE.finditer(code_only(source)))), 1)

    def test_ordinary_string_ending_in_r_is_not_raw_string(self):
        source = 'name = "COMPRESSOR"; // R"(not code)"\n'
        self.assertIn('"COMPRESSOR"', code_only(source))

    def test_actual_raw_string_requires_explicit_parser_update(self):
        with self.assertRaisesRegex(ValueError, "Raw string"):
            code_only('auto text = R"(some text)";')

    def test_root_local_cmake_subdirectories_exist(self):
        source = (PROJECT / "CMakeLists.txt").read_text(encoding="utf-8")
        paths = re.findall(r"add_subdirectory\(([a-zA-Z0-9_-]+)\)", source)
        self.assertIn("tests", paths)
        for name in paths:
            with self.subTest(directory=name):
                self.assertTrue((PROJECT / name / "CMakeLists.txt").is_file())
        # Отдельная проверка существующего локального инструмента, чей путь задан переменной.
        self.assertTrue((PROJECT / "tools/rrs-vl80-tcp-probe/CMakeLists.txt").is_file())

    def test_cmake_test_input_paths_exist(self):
        source = (PROJECT / "tests/CMakeLists.txt").read_text(encoding="utf-8")
        paths = re.findall(r'\$\{(CMAKE_CURRENT_SOURCE_DIR|_project_root)\}/([^"\s;)]+)', source)
        self.assertGreaterEqual(len(paths), 15)
        for variable, relative in paths:
            base = PROJECT / "tests" if variable == "CMAKE_CURRENT_SOURCE_DIR" else PROJECT
            with self.subTest(path=relative):
                self.assertTrue((base / relative).exists(), relative)
        # Generated .inc отсутствуют в исходниках намеренно: их создаёт custom command.
        for generated in ("native_guard.inc", "td_lamp.inc", "profile_inputs.inc"):
            self.assertIn(generated, source)


    def test_hose_spatial_geometry_contract(self):
        for line, file, ends in (
            ("bp", "brakes-equipment", ("fwd", "bwd")),
            ("fl", "pneumo-supply", ("fwd", "bwd")),
            ("bc", "brakes-control", ("fwd", "bwd")),
            ("il", "brakes-control", ("bwd",)),
        ):
            with self.subTest(line=line):
                cfg = ET.parse(PROJECT / f"cfg/vehicles/vl80s/pneumo-hose-{line.upper()}.xml").getroot().find("Device")
                self.assertEqual(cfg.findtext("Order"), "6")
                self.assertEqual(cfg.findtext("LinesNum"), "0")
                self.assertEqual(len([float(v) for v in cfg.findtext("RootPosition").split()]), 3)
                middle, head = (float(cfg.findtext(k)) for k in ("MiddleLength", "HeadLength"))
                self.assertGreater(middle, 0)
                self.assertGreater(head, 0)
                if line == "il":
                    self.assertAlmostEqual(middle + head, 0.710)
                init = code_only((PROJECT / f"vl80s/src/vl80s-init-{file}.cpp").read_text(encoding="utf-8"))
                step = code_only((PROJECT / f"vl80s/src/vl80s-step-{file}.cpp").read_text(encoding="utf-8"))
                for end in ends:
                    hose = f"hose_{line}_{end}"
                    sign = "-" if end == "bwd" else ""
                    self.assertRegex(init, rf'{hose}->read_config\("pneumo-hose-{line.upper()}",\s*custom_cfg_dir\)')
                    self.assertNotRegex(step, rf'{hose}->(?:setCoord|setShiftSide)\(')
                    self.assertRegex(step, rf'{hose}->setVehiclePosition\(\s*profile_point_data.position,\s*{sign}profile_point_data.right,\s*{sign}profile_point_data.orth,\s*profile_point_data.up\s*\)')


    def test_sme_native_routing(self):
        for profile in ("vl80s", "vl80s-inactive"):
            _, io = load_profile(profile)
            for id, key in ((192, "KEY_Minus"), (193, "KEY_Equals")):
                node = next(n for n in io.findall("Control") if n.findtext("ID") == str(id))
                for field, value in (("Type", "Switcher"), ("NumPositions", "3"),
                                     ("MinValue", "0"), ("MaxValue", "2"), ("value", "1.0"),
                                     ("SpringReturnLow", "0"), ("SpringReturnHigh", "2"),
                                     ("KeyNameInc", key), ("KeyNameDec", key),
                                     ("KeyModIncName", "Shift"), ("KeyModDecName", "Ctrl")):
                    self.assertEqual(node.findtext(field), value)
                self.assertIsNone(node.find("value1"))
        step = code_only((PROJECT / "vl80s/src/vl80s-step-sme.cpp").read_text(encoding="utf-8"))
        for end in ("fwd", "bwd"):
            obj = "sme_" + end
            self.assertIn(f"{obj}->setControl(nullptr);", step)
            self.assertIn(f"switch (hoseCommand(CTRL_SME_{end.upper()}))", step)
            self.assertIn(f"case 0: {obj}->disconnect(); break;", step)
            self.assertIn(f"case 2: {obj}->connect(); break;", step)
            self.assertNotIn(f"{obj}->setControl(&pressed_keys", step)
            self.assertLess(step.index(f"{obj}->setControl(nullptr);"), step.index(f"{obj}->step(t, dt);"))

    def test_km84_native_reset_contract(self):
        # XML contract only: actual Viewer key processing is a separate live test.
        for profile in ("vl80s", "vl80s-inactive"):
            _, io = load_profile(profile)
            for control_id, kind, key, reset, maximum in (
                (128, "Switcher", "KEY_S", "1", "5"),
                (129, "Switcher", "KEY_D", "1", "7"),
                (168, "Axis", "KEY_E", "0", "1"),
            ):
                with self.subTest(profile=profile, control_id=control_id):
                    nodes = [n for n in io.findall("Control")
                             if n.findtext("ID") == str(control_id)]
                    self.assertEqual(len(nodes), 1)
                    node = nodes[0]
                    for field, expected in (
                        ("Type", kind), ("ResetKey", key),
                        ("ResetModkey", "Ctrl"), ("PositionForReset", reset),
                        ("MinValue", "0"), ("MaxValue", maximum),
                        ("KeyNameDec", key),
                    ):
                        self.assertEqual(node.findtext(field), expected)
                    self.assertFalse(node.findtext("KeyModDecName"))
                    if control_id == 129:
                        self.assertEqual(node.findtext("SpringReturnLow"), "0")
                        self.assertEqual(node.findtext("SpringReturnHigh"), "7")
                        self.assertEqual(node.findtext("NumPositions"), "8")

    def test_km84_sme_order_contract(self):
        # Source contract, not a dynamic simulation.
        src = PROJECT / "vl80s/src"
        cycle = code_only((src / "vl80s.cpp").read_text(encoding="utf-8"))
        order = [cycle.index(call) for call in (
            "stepControls(t, dt);", "stepSME(t, dt);",
            "stepCouplings(t, dt);", "stepPowerControlCircuit(t, dt);")]
        self.assertEqual(order, sorted(order))
        controls = code_only((src / "vl80s-step-controls.cpp").read_text(encoding="utf-8"))
        guard = controls.index("sme_fwd->getSignal(SME_NO_REVERS_HANDLE)")
        command = controls.index("km->insertReversHandle(controlBool(CTRL_REVERS_INSERTION));", guard)
        block = controls[guard:command]
        self.assertIn("sme_bwd->getSignal(SME_NO_REVERS_HANDLE)", block)
        self.assertIn("km->insertReversHandle(false);", block)
        self.assertIn("else", block)
        sme = code_only((src / "vl80s-step-sme.cpp").read_text(encoding="utf-8"))
        self.assertRegex(sme, r"if\s*\(km->isReversHandle\(\)\)\s*\{\s*sme_fwd->setSignal\(SME_NO_REVERS_HANDLE, 1.0\);")
        power = code_only((src / "vl80s-step-power-control-circuit.cpp").read_text(encoding="utf-8"))
        start = power.index("sme_fwd->getSignal(SME_NO_REVERS_HANDLE)")
        end = power.index("km->step(t, dt);", start)
        block = power[start:end]
        self.assertIn("sme_bwd->getSignal(SME_NO_REVERS_HANDLE)", block)
        reset = [block.index(call) for call in (
            "km->setBrakeHandlePos(BRAKE_POS_0);",
            "km->setMainHandlePos(POS_0);",
            "km->setReversHandlePos(REVERS_POS_0);",
            "km->insertReversHandle(false);")]
        self.assertEqual(reset, sorted(reset))

    def test_horn_whistle_independent_wires(self):
        for shield in (225, 228):
            src = code_only((PROJECT / f"vl80-equipment/src/shield-{shield}.cpp").read_text(encoding="utf-8"))
            for wire, button in (("N178", "TUMBLER_SVISTOK"), ("E57", "TUMBLER_TIFON")):
                with self.subTest(shield=shield, wire=wire):
                    self.assertRegex(src, rf"output_wire\[{wire}\]\s*=\s*input_wire\[N014\]\s*\*\s*static_cast<double>\(tumbler\[{button}\]\.getState\(\)\);")


    def test_native_sound_first_package(self):
        # Static publication contract; not an audio playback or SDK build test.
        import re
        header = code_only((PROJECT / "vl80s/include/vl80s-signals.h").read_text(encoding="utf-8"))
        out = code_only((PROJECT / "vl80-equipment/include/vl80-out-signals.h").read_text(encoding="utf-8"))
        src = code_only((PROJECT / "vl80s/src/vl80s-sounds.cpp").read_text(encoding="utf-8"))
        names = ("REVERS_HANDLE_INSERTED", "REVERS_HANDLE_REMOVED",
                 "BRAKE_LOCK_HANDLE_INSERTED", "BRAKE_LOCK_HANDLE_REMOVED",
                 "EPK_KEY_INSERTED", "EPK_KEY_REMOVED", "LK51", "LK52",
                 "LK53", "LK54", "CONTACTOR46", "CONTACTOR47", "RELAY_K135")
        self.assertRegex(out, r"VL80_OUT_SIGNALS_NUM\s*=\s*2400\b")
        for idx, name in enumerate(names, 1380):
            with self.subTest(signal=name):
                self.assertEqual(len(re.findall(r"\b\w+\s*=\s*" + str(idx) + r"\b", header)), 1)
                self.assertRegex(header, rf"\bSOUND_{name}\s*=\s*{idx}\b")
                self.assertNotRegex(out, rf"=\s*{idx}\b")
                self.assertEqual(len(re.findall(rf"analogSignal\[SOUND_{name}\]\s*=", src)), 1)
        km = code_only((PROJECT / "vl80-equipment/src/km-84.cpp").read_text(encoding="utf-8"))
        for event, edge in (("HANDLE_INSERTED_SOUND", "ON_SOUND"), ("HANDLE_REMOVED_SOUND", "OFF_SOUND")):
            for method in ("getSoundState", "getSoundSignal"):
                self.assertRegex(km, rf"if\s*\(idx == {event}\)\s*return is_revers_handle\.{method}\(Trigger::{edge}\);")
        self.assertRegex(km, r"if\s*\(revers_pos == REVERS_POS_0\)\s*\{\s*is_revers_handle\.reset\(\);")


    def test_extended_shield_sound_contract(self):
        import re
        header = code_only((PROJECT / "vl80s/include/vl80s-signals.h").read_text(encoding="utf-8"))
        out = code_only((PROJECT / "vl80-equipment/include/vl80-out-signals.h").read_text(encoding="utf-8"))
        src = code_only((PROJECT / "vl80s/src/vl80s-sounds.cpp").read_text(encoding="utf-8"))
        self.assertRegex(out, r"VL80_OUT_SIGNALS_NUM\s*=\s*2400\b")
        idx = 1400
        for shield, count in ((225,15),(226,3),(227,7),(228,3),(229,1)):
            device = code_only((PROJECT / f"vl80-equipment/include/shield-{shield}.h").read_text(encoding="utf-8"))
            controls = re.findall(r"\b(TUMBLER_\w+)\s*=\s*\d+", device)
            self.assertEqual(len(controls), count)
            for control in controls:
                for edge in ("ON", "OFF"):
                    name = f"SOUND_S{shield}_{control[8:]}_{edge}"
                    self.assertRegex(header, rf"\b{name}\s*=\s*{idx}\b")
                    self.assertEqual(len(re.findall(rf"\b\w+\s*=\s*{idx}\b", header)), 1)
                    self.assertNotRegex(out, rf"=\s*{idx}\b")
                    self.assertIn(f"shield_{shield}->getTumblerSoundSignal(Shield_{shield}::{control}, Trigger::{edge}_SOUND)", src)
                    self.assertEqual(len(re.findall(rf"analogSignal\[{name}\]\s*=", src)), 1)
                    idx += 1
        self.assertEqual(idx, 1458)


    def test_auxiliary_sound_contract(self):
        init = code_only((PROJECT / "vl80s/src/vl80s-init-aux-machines.cpp").read_text(encoding="utf-8"))
        src = code_only((PROJECT / "vl80s/src/vl80s-sounds.cpp").read_text(encoding="utf-8"))
        cfg = ET.parse(PROJECT / "cfg/vehicles/vl80s/motor-fan-vl80s.xml").getroot()
        self.assertEqual(cfg.findtext("Device/RegulateSoundByOnOff"), "0")
        self.assertEqual(cfg.findtext("Device/RegulateSoundByPitch"), "1")
        self.assertIn("fan->RegulateSoundByOnOff(false)", init)
        self.assertIn("fan->RegulateSoundByPitch(true)", init)
        for i in range(1, 5):
            self.assertRegex(src, rf"analogSignal\[SOUND_FAN{i}\]\s*=\s*motor_fans\[FAN{i}_IDX\]->getSoundSignal\(\)")
        self.assertRegex(src, r"analogSignal\[SOUND_OIL_PUMP\]\s*=\s*oil_pump \? oil_pump->getSoundSignal\(\) : 0.0f")


    def test_ted_native_speed_band_contract(self):
        header = code_only((PROJECT / "vl80s/include/vl80s-signals.h").read_text(encoding="utf-8"))
        out = code_only((PROJECT / "vl80-equipment/include/vl80-out-signals.h").read_text(encoding="utf-8"))
        src = code_only((PROJECT / "vl80s/src/vl80s-sounds.cpp").read_text(encoding="utf-8"))
        bands = [(4,6)] + [(v,v+2) for v in range(6,140,2)]
        self.assertIn("for (auto *ted : traction_motor)", src)
        self.assertIn("ted && qAbs(ted->getAncorCurrent()) >= 100.0", src)
        for idx,(lo,hi) in enumerate(bands,1513):
            name = f"SOUND_TED_{lo}_{hi}"
            self.assertRegex(header, rf"\b{name}\s*=\s*{idx}\b")
            self.assertEqual(len(re.findall(rf"\b\w+\s*=\s*{idx}\b", header)),1)
            self.assertNotRegex(out, rf"=\s*{idx}\b")
            self.assertEqual(len(re.findall(rf"analogSignal\[{name}\]\s*=",src)),1)
            if lo == 4:
                self.assertRegex(src, rf"analogSignal\[{name}\].*Vkmh > 0.5.*Vkmh <=\s*6.*is_motors_On")
            elif lo == 138:
                self.assertRegex(src, rf"analogSignal\[{name}\].*Vkmh > 138.*is_motors_On")
            else:
                self.assertRegex(src, rf"analogSignal\[{name}\].*Vkmh > {lo}\).*Vkmh <=\s*{hi}\).*is_motors_On")


    def test_pneumatic_sound_contract(self):
        header = code_only((PROJECT / "vl80s/include/vl80s-signals.h").read_text(encoding="utf-8"))
        out = code_only((PROJECT / "vl80-equipment/include/vl80-out-signals.h").read_text(encoding="utf-8"))
        src = code_only((PROJECT / "vl80s/src/vl80s-sounds.cpp").read_text(encoding="utf-8"))
        entries = []
        for p in ("fl_fwd","fl_bwd","bp_fwd","bp_bwd","il_bwd","bc_fwd","bc_bwd"):
            entries += [(f"anglecock_{p}", "PneumoAngleCock", e) for e in ("OPEN_SOUND","CLOSE_SOUND","DRAIN_FLOW_SOUND")]
            entries += [(f"hose_{p}", "PneumoHose", e) for e in ("CONNECT_SOUND","DISCONNECT_SOUND","PIPE_DRAIN_FLOW_SOUND")]
        for p in ("vz104","kep6"):
            entries += [(f"valve_{p}", "PneumoElectroValve", e) for e in ("OPEN_SOUND","CLOSE_SOUND","DRAIN_FLOW_SOUND")]
        for p in ("pant","ad_bp","ad_il"):
            entries += [(f"shutoff_{p}", "PneumoShutoffValve", e) for e in ("OPEN_SOUND","CLOSE_SOUND","DRAIN_FLOW_SOUND")]
        self.assertEqual(len(entries),57)
        for idx,(ptr,cls,event) in enumerate(entries,1581):
            name = f"SOUND_{ptr.upper()}_{event}"
            self.assertRegex(header, rf"\b{name}\s*=\s*{idx}\b")
            self.assertEqual(len(re.findall(rf"\b\w+\s*=\s*{idx}\b",header)),1)
            self.assertNotRegex(out, rf"=\s*{idx}\b")
            self.assertEqual(len(re.findall(rf"analogSignal\[{name}\]\s*=",src)),1)
            self.assertIn(f"{ptr} ? {ptr}->getSoundSignal({cls}::{event}) : 0.0f",src)


    def test_native_pneumatic_sound_contract(self):
        header = code_only((PROJECT / "vl80s/include/vl80s-signals.h").read_text(encoding="utf-8"))
        out = code_only((PROJECT / "vl80-equipment/include/vl80-out-signals.h").read_text(encoding="utf-8"))
        src = code_only((PROJECT / "vl80s/src/vl80s-sounds.cpp").read_text(encoding="utf-8"))
        devices = []
        for end in ("fl_fwd","fl_bwd","bp_fwd","bp_bwd","il_bwd","bc_fwd","bc_bwd"):
            devices.extend([(f"anglecock_{end}","PneumoAngleCock",("OPEN_SOUND","CLOSE_SOUND","DRAIN_FLOW_SOUND")),
                            (f"hose_{end}","PneumoHose",("CONNECT_SOUND","DISCONNECT_SOUND","PIPE_DRAIN_FLOW_SOUND"))])
        for name, cls in (("valve_vz104","PneumoElectroValve"),("valve_kep6","PneumoElectroValve"),("shutoff_pant","PneumoShutoffValve"),("shutoff_ad_bp","PneumoShutoffValve"),("shutoff_ad_il","PneumoShutoffValve")):
            devices.append((name,cls,("OPEN_SOUND","CLOSE_SOUND","DRAIN_FLOW_SOUND")))
        idx = 1581
        for ptr,cls,events in devices:
            for event in events:
                name = f"SOUND_{ptr.upper()}_{event}"
                self.assertRegex(header, rf"\b{name}\s*=\s*{idx}\b")
                self.assertEqual(len(re.findall(rf"\b\w+\s*=\s*{idx}\b",header)),1)
                self.assertNotRegex(out,rf"=\s*{idx}\b")
                self.assertIn(f"analogSignal[{name}] = {ptr} ? {ptr}->getSoundSignal({cls}::{event}) : 0.0f;",src)
                self.assertEqual(len(re.findall(rf"analogSignal\[{name}\]\s*=",src)),1)
                idx += 1
        self.assertEqual(idx,1638)

    def test_rt_protection_sound_contract(self):
        header = code_only((PROJECT / "vl80s/include/vl80s-signals.h").read_text(encoding="utf-8"))
        out = code_only((PROJECT / "vl80-equipment/include/vl80-out-signals.h").read_text(encoding="utf-8"))
        src = code_only((PROJECT / "vl80s/src/vl80s-sounds.cpp").read_text(encoding="utf-8"))
        owner = code_only((PROJECT / "vl80s/include/vl80s.h").read_text(encoding="utf-8"))
        states = [(f"RPT{i+1}", f"rpt_trip[{i}]") for i in range(4)]
        states += [("RTV1", "rtv1_trip"), ("RTV2", "rtv2_trip")]
        self.assertIn("std::array<Trigger, 26> apparatus_sound_edges", owner)
        self.assertIn("std::array<bool, 26> apparatus_sound_initialized", owner)
        self.assertIn("vl80_audio::observeApparatus(apparatus_sound_edges[idx]", src)
        for offset, (relay, state) in enumerate(states):
            name = f"SOUND_PROTECTION_{relay}"
            idx = 1638 + offset
            self.assertRegex(header, rf"\b{name}\s*=\s*{idx}\b")
            self.assertEqual(len(re.findall(rf"\b\w+\s*=\s*{idx}\b", header)), 1)
            self.assertNotRegex(out, rf"=\s*{idx}\b")
            self.assertEqual(len(re.findall(rf"analogSignal\[{name}\]\s*=", src)), 1)
            self.assertIn(f"analogSignal[{name}] = apparatusSound({16+offset}, true, {state});", src)
        slots = re.findall(r"=\s*apparatusSound\((\d+),", src)
        self.assertEqual(sorted(map(int, slots)), list(range(26)))
        cooling = [("CONTACTOR129", "isContactor129Closed"),
                   ("CONTACTOR130", "isContactor130Closed"),
                   ("CONTACTOR133", "isContactor133Closed"),
                   ("RELAY247", "isRelay247Energized")]
        for offset, (key, getter) in enumerate(cooling):
            name = f"SOUND_{key}"
            idx = 1695 + offset
            self.assertRegex(header, rf"\b{name}\s*=\s*{idx}\b")
            self.assertEqual(len(re.findall(rf"\b\w+\s*=\s*{idx}\b", header)), 1)
            self.assertNotRegex(out, rf"=\s*{idx}\b")
            self.assertEqual(len(re.findall(rf"analogSignal\[{name}\]\s*=", src)), 1)
            self.assertIn(f"analogSignal[{name}] = apparatusSound({22+offset}, transformer_cooling_control != nullptr, transformer_cooling_control && transformer_cooling_control->{getter}());", src)

if __name__ == "__main__":
    unittest.main()