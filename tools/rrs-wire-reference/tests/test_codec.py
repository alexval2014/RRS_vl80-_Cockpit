"""R3: independent literal wire vectors, boundaries and malformed packets.

No Qt, network, third-party dependencies or project build are used.
These tests verify the Python implementation against the documented contract,
not interoperability with a live producer.
"""
import contextlib
import io
import json
import math
from pathlib import Path
import struct
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
import rrs_uncompressed_codec as codec

VECTORS = json.loads((ROOT / "golden_vectors.json").read_text(encoding="utf-8"))["vectors"]
BY_NAME = {item["name"]: bytes.fromhex(item["hex"]) for item in VECTORS}
FEEDBACK = BY_NAME["feedback_three_values"]


def envelope(payload, stype=41):
    """Independent fixture builder; never calls the codec under test."""
    return struct.pack(">IBBI", 10 + len(payload), stype, 0, len(payload)) + payload


def changed(data, offset, replacement):
    return data[:offset] + replacement + data[offset + len(replacement):]


class GoldenTests(unittest.TestCase):
    def test_all_eight_literal_vectors(self):
        operations = {"get": codec.make_get_vehicle_signals,
                      "control": codec.make_control, "priority": codec.make_set_priority}
        for vector in VECTORS:
            with self.subTest(vector=vector["name"]):
                expected = bytes.fromhex(vector["hex"])
                self.assertEqual(len(expected), vector["size"])
                if vector["operation"] == "feedback":
                    self.assertEqual(codec.parse_vehicle_signals_frame(
                        expected, expected_vehicle=vector["vehicle"]),
                        (vector["vehicle"], vector["values"]))
                else:
                    self.assertEqual(operations[vector["operation"]](*vector["args"]), expected)

    def test_command_field_offsets_and_widths(self):
        packet = codec.make_control(0x01020304, 0x05060708, 0x090a, -2.5, 4)
        self.assertEqual(len(packet), 29)
        self.assertEqual(packet[:10], bytes.fromhex("0000001d1e0000000013"))
        self.assertEqual(packet[10:20], bytes.fromhex("0102030405060708090a"))
        self.assertEqual(packet[20:28], bytes.fromhex("c004000000000000"))
        self.assertEqual(packet[28:], b"\x04")

    def test_float32_rounding_precedes_double_encoding(self):
        wire_value = codec.make_control(7, 1, 187, 0.1)[20:28]
        self.assertEqual(wire_value.hex(), "3fb99999a0000000")
        self.assertNotEqual(wire_value, struct.pack(">d", 0.1))

    def test_negative_zero_sign_is_preserved(self):
        packet = codec.make_control(7, 0, 187, -0.0)
        self.assertEqual(packet[20:28].hex(), "8000000000000000")
        values = codec.parse_vehicle_signals_frame(envelope(
            bytes.fromhex("00000007000000018000000000000000")))[1]
        self.assertEqual(math.copysign(1.0, values[0]), -1.0)

    def test_signal_double_is_narrowed_like_qt_float_destination(self):
        payload = struct.pack(">iId", 7, 1, 0.1)
        self.assertEqual(codec.parse_vehicle_signals_payload(payload)[1], [0.10000000149011612])

    def test_underflow_rounds_to_zero(self):
        self.assertEqual(codec.make_control(7, 0, 1, 1e-100)[20:28], b"\0" * 8)

    def test_feedback_1400_signal_size(self):
        payload = struct.pack(">iI", 7, 1400) + bytes.fromhex("3ff0000000000000") * 1400
        packet = envelope(payload)
        self.assertEqual(len(payload), 11208)
        self.assertEqual(len(packet), 11218)
        self.assertEqual(codec.parse_vehicle_signals_frame(packet), (7, [1.0] * 1400))

    def test_maximum_signal_count(self):
        packet = envelope(struct.pack(">iI", 7, 65536) + b"\0" * (8 * 65536))
        self.assertEqual(len(packet), codec.MAX_FRAME_BYTES)
        vehicle, values = codec.parse_vehicle_signals_frame(packet)
        self.assertEqual(vehicle, 7)
        self.assertEqual(len(values), 65536)
        self.assertTrue(all(value == 0.0 for value in values))

    def test_integer_boundaries_and_all_priority_values(self):
        for priority in range(5):
            with self.subTest(priority=priority):
                packet = codec.make_control(0x7fffffff, 0x7fffffff, 0xffff, 1.0, priority)
                self.assertEqual(packet[10:20], bytes.fromhex("7fffffff7fffffffffff"))
                self.assertEqual(packet[28], priority)
                self.assertEqual(codec.make_set_priority(0, priority)[-1], priority)
        self.assertEqual(codec.make_control(0, 0, 0, 0)[10:20], b"\0" * 10)

    def test_finite_float32_extrema(self):
        maximum = float.fromhex("0x1.fffffep+127")
        for value in (maximum, -maximum):
            with self.subTest(value=value):
                self.assertEqual(struct.unpack(">d", codec.make_control(0, 0, 0, value)[20:28])[0], value)
                self.assertEqual(codec.parse_vehicle_signals_payload(struct.pack(">iId", 0, 1, value)),
                                 (0, [value]))

    def test_bytearray_input(self):
        self.assertEqual(codec.parse_vehicle_signals_frame(bytearray(FEEDBACK)), (7, [1.0, 2.0, 3.5]))
        self.assertEqual(codec.make_uncompressed_frame(41, bytearray(FEEDBACK[10:])), FEEDBACK)

    def test_generic_empty_qbytearray_is_valid(self):
        packet = bytes.fromhex("0000000a000000000000")
        self.assertEqual(codec.make_uncompressed_frame(0, b""), packet)
        self.assertEqual(codec.parse_uncompressed_frame(packet).payload, b"")

    def test_self_test_runs(self):
        with contextlib.redirect_stdout(io.StringIO()) as captured:
            codec.self_test()
        self.assertIn("actual Qt/RRS interoperability NOT tested", captured.getvalue())


class MalformedFrameTests(unittest.TestCase):
    def test_every_truncated_prefix(self):
        for name, packet in BY_NAME.items():
            for size in range(len(packet)):
                with self.subTest(vector=name, size=size):
                    with self.assertRaises(ValueError):
                        codec.parse_uncompressed_frame(packet[:size])

    def test_total_size_mismatch(self):
        for size in (0, 9, len(FEEDBACK) - 1, len(FEEDBACK) + 1, 0xffffffff):
            with self.subTest(size=size), self.assertRaises(ValueError):
                codec.parse_uncompressed_frame(changed(FEEDBACK, 0, struct.pack(">I", size)))

    def test_inner_length_mismatch_in_both_directions(self):
        for size in (0, len(FEEDBACK) - 11, len(FEEDBACK) - 9):
            with self.subTest(size=size), self.assertRaises(ValueError):
                codec.parse_uncompressed_frame(changed(FEEDBACK, 6, struct.pack(">I", size)))

    def test_trailing_data_with_correct_outer_length(self):
        packet = changed(FEEDBACK, 0, struct.pack(">I", len(FEEDBACK) + 1)) + b"\0"
        with self.assertRaises(ValueError):
            codec.parse_uncompressed_frame(packet)

    def test_concatenated_frames_are_not_one_frame(self):
        with self.assertRaises(ValueError):
            codec.parse_uncompressed_frame(FEEDBACK + FEEDBACK)

    def test_null_and_extended_qbytearray_lengths(self):
        for size in (0xffffffff, 0xfffffffe):
            with self.subTest(size=size), self.assertRaises(ValueError):
                codec.parse_uncompressed_frame(changed(FEEDBACK, 6, struct.pack(">I", size)))

    def test_compressed_packet_is_explicitly_unsupported(self):
        # Сжатый формат содержит ещё original_size; содержимое не распаковываем.
        packet = struct.pack(">IBBII", 15, 41, 1, 11208, 1) + b"X"
        with self.assertRaisesRegex(ValueError, "compressed frame"):
            codec.parse_uncompressed_frame(packet)

    def test_invalid_compression_flags(self):
        for flag in (2, 128, 255):
            with self.subTest(flag=flag), self.assertRaisesRegex(ValueError, "invalid compression"):
                codec.parse_uncompressed_frame(changed(FEEDBACK, 5, bytes([flag])))

    def test_oversized_frame_and_payload(self):
        with self.assertRaises(ValueError):
            codec.parse_uncompressed_frame(b"\0" * (codec.MAX_FRAME_BYTES + 1))
        with self.assertRaises(ValueError):
            codec.make_uncompressed_frame(41, b"\0" * (codec.MAX_PAYLOAD_BYTES + 1))
        with self.assertRaises(ValueError):
            codec.parse_vehicle_signals_payload(b"\0" * (codec.MAX_PAYLOAD_BYTES + 1))

    def test_wrong_feedback_type(self):
        for stype in (0, 30, 40, 42, 255):
            with self.subTest(stype=stype), self.assertRaises(ValueError):
                codec.parse_vehicle_signals_frame(changed(FEEDBACK, 4, bytes([stype])))

    def test_old_float32_feedback_is_rejected(self):
        packet = envelope(struct.pack(">iI3f", 7, 3, 1.0, 2.0, 3.5))
        with self.assertRaises(ValueError):
            codec.parse_vehicle_signals_frame(packet)

    def test_short_signal_header(self):
        for size in range(8):
            with self.subTest(size=size), self.assertRaises(ValueError):
                codec.parse_vehicle_signals_payload(b"\0" * size)

    def test_invalid_counts_before_allocation(self):
        for count in (0, 65537, 0xffffffff):
            with self.subTest(count=count), self.assertRaisesRegex(ValueError, "signal count"):
                codec.parse_vehicle_signals_payload(struct.pack(">iI", 7, count))

    def test_signal_payload_trailing_or_missing_bytes(self):
        for payload in (FEEDBACK[10:] + b"\0", FEEDBACK[10:-1], FEEDBACK[10:] + b"\0" * 8):
            with self.subTest(length=len(payload)), self.assertRaises(ValueError):
                codec.parse_vehicle_signals_payload(payload)

    def test_feedback_vehicle_mismatch_and_negative_vehicle(self):
        with self.assertRaises(ValueError):
            codec.parse_vehicle_signals_frame(FEEDBACK, expected_vehicle=8)
        with self.assertRaises(ValueError):
            codec.parse_vehicle_signals_frame(changed(FEEDBACK, 10, b"\xff" * 4))

    def test_nonfinite_and_float32_overflow_signals(self):
        for value in (float("nan"), float("inf"), -float("inf"), 1e300, -1e300):
            with self.subTest(value=value), self.assertRaises(ValueError):
                codec.parse_vehicle_signals_payload(struct.pack(">iId", 7, 1, value))


class EncoderValidationTests(unittest.TestCase):
    def test_invalid_vehicle_for_all_encoders(self):
        for value in (-1, 0x80000000, True, "7", 7.5):
            for operation in (lambda v: codec.make_control(v, 0, 187, 1),
                              codec.make_get_vehicle_signals,
                              lambda v: codec.make_set_priority(v, 1)):
                with self.subTest(value=value), self.assertRaises((ValueError, TypeError)):
                    operation(value)

    def test_invalid_cab(self):
        for cab in (-1, 0x80000000, False, 1.5):
            with self.subTest(cab=cab), self.assertRaises((ValueError, TypeError)):
                codec.make_control(7, cab, 187, 1)

    def test_invalid_control_id(self):
        for control_id in (-1, 65536, True, "187"):
            with self.subTest(control_id=control_id), self.assertRaises((ValueError, TypeError)):
                codec.make_control(7, 0, control_id, 1)

    def test_invalid_priority(self):
        for priority in (-1, 5, 127, 128, True, "1"):
            with self.subTest(priority=priority):
                with self.assertRaises((ValueError, TypeError)):
                    codec.make_control(7, 0, 187, 1, priority)
                with self.assertRaises((ValueError, TypeError)):
                    codec.make_set_priority(7, priority)

    def test_invalid_command_value(self):
        for value in (float("nan"), float("inf"), -float("inf"), 1e300, 10**1000, True, "1.0"):
            with self.subTest(value=str(value)[:20]), self.assertRaises((ValueError, TypeError)):
                codec.make_control(7, 0, 187, value)

    def test_compression_argument_is_boolean(self):
        for value in (0, 1, 2, None, "false"):
            with self.subTest(value=value), self.assertRaises(TypeError):
                codec.make_get_vehicle_signals(7, value)

    def test_invalid_stype(self):
        for value in (-1, 256, True, "41"):
            with self.subTest(value=value), self.assertRaises((ValueError, TypeError)):
                codec.make_uncompressed_frame(value, b"")

    def test_input_types_are_not_silently_coerced(self):
        for value in ("abc", [0] * 10, None, 100):
            with self.subTest(value=value):
                with self.assertRaises(TypeError):
                    codec.parse_uncompressed_frame(value)
                with self.assertRaises(TypeError):
                    codec.qbytearray(value)
                with self.assertRaises(TypeError):
                    codec.parse_vehicle_signals_payload(value)


if __name__ == "__main__":
    unittest.main()
