#!/usr/bin/env python3
"""
Reference codec for the *uncompressed* RRS 1.10 hardware profile (R3).

This is NOT production WT32 firmware.
It exists to make the Qt/QDataStream byte layout explicit and testable.

Wire contract: maisvendoo/RRS commit 12bcc7490eab0010a8eb8355dcb4a839cf3b167b.
See README.md for profile limits and the upstream compression-flag issue.
"""

from __future__ import annotations

import math
import struct
from dataclasses import dataclass
from typing import List, Optional

STYPE_SEND_VEHICLE_CONTROL_COMMAND = 30
STYPE_GET_VEHICLE_SIGNALS = 40
STYPE_VEHICLE_SIGNALS = 41
STYPE_SET_VEHICLE_CONTROL_PRIORITY = 42

CTRL_PRIORITY_HARDWARE = 1
CTRL_PRIORITY_FULL = 2

MAX_SIGNALS = 65536
# Лимит профиля, а не универсальное ограничение протокола RRS/Qt.
MAX_FRAME_BYTES = 18 + 8 * MAX_SIGNALS
MAX_PAYLOAD_BYTES = MAX_FRAME_BYTES - 10
VALID_PRIORITIES = frozenset(range(5))  # GOT, HARDWARE, FULL, LIMITED, GUEST

# QDataStream default byte order is BigEndian. The packet fields used here are
# fixed-width primitive types plus QByteArray (quint32 length + raw bytes).
# В RRS используется default DoublePrecision: C++ float сначала имеет точность
# binary32, затем передаётся как binary64. Простое pack('>d', 0.1) не повторяет
# Qt float(0.1): сначала нужно округлить Python float до binary32.


def _integer(value: int, name: str, minimum: int, maximum: int) -> int:
    if not isinstance(value, int) or isinstance(value, bool):
        raise TypeError(f"{name} must be an integer")
    if not minimum <= value <= maximum:
        raise ValueError(f"{name} out of range [{minimum}, {maximum}]")
    return value


def _vehicle(value: int) -> int:
    return _integer(value, "vehicle", 0, 0x7fffffff)


def _priority(value: int) -> int:
    return _integer(value, "priority", min(VALID_PRIORITIES), max(VALID_PRIORITIES))


def _bytes(value: bytes, name: str, limit: int) -> bytes:
    if not isinstance(value, (bytes, bytearray)):
        raise TypeError(f"{name} must be bytes or bytearray")
    if len(value) > limit:
        raise ValueError(f"{name} exceeds hardware-profile limit {limit}")
    return bytes(value)


def _float32(value: float) -> float:
    if not isinstance(value, (int, float)) or isinstance(value, bool):
        raise TypeError("signal value must be a real number")
    try:
        result = struct.unpack(">f", struct.pack(">f", value))[0]
    except (OverflowError, struct.error) as exc:
        raise ValueError("signal value is outside finite float32 range") from exc
    if not math.isfinite(result):
        raise ValueError("non-finite signal value")
    return result

@dataclass
class Frame:
    stype: int
    is_compression: bool
    payload: bytes

def qbytearray(data: bytes) -> bytes:
    data = _bytes(data, "QByteArray", MAX_PAYLOAD_BYTES)
    return struct.pack(">I", len(data)) + data

def make_uncompressed_frame(stype: int, payload: bytes) -> bytes:
    # uint32 size + uint8 stype + bool(uint8) + QByteArray length(uint32) + data
    _integer(stype, "stype", 0, 255)
    payload = _bytes(payload, "payload", MAX_PAYLOAD_BYTES)
    total_size = 4 + 1 + 1 + 4 + len(payload)
    return (
        struct.pack(">I", total_size)
        + struct.pack(">B", stype)
        + struct.pack(">B", 0)
        + qbytearray(payload)
    )

def parse_uncompressed_frame(data: bytes) -> Frame:
    """Decode exactly one complete frame; TCP buffering belongs to the caller."""
    data = _bytes(data, "frame", MAX_FRAME_BYTES)
    if len(data) < 10:
        raise ValueError("frame too short")

    total_size, = struct.unpack_from(">I", data, 0)
    if total_size != len(data):
        raise ValueError(f"size mismatch: header={total_size}, actual={len(data)}")

    stype = data[4]
    if data[5] not in (0, 1):
        raise ValueError("invalid compression flag (expected 0 or 1)")
    if data[5] == 1:
        raise ValueError("compressed frame is outside Hardware Profile v0.1")

    payload_len, = struct.unpack_from(">I", data, 6)
    # Спецмаркеры Qt: null и extended length не входят в ограниченный профиль.
    if payload_len in (0xffffffff, 0xfffffffe):
        raise ValueError("null/extended QByteArray is outside hardware profile")
    if payload_len != len(data) - 10:
        raise ValueError("QByteArray length does not exactly match frame payload")
    return Frame(stype, False, data[10:])

def make_control(vehicle: int, cab: int, control_id: int, value: float,
                 priority: int = CTRL_PRIORITY_HARDWARE) -> bytes:
    _vehicle(vehicle)
    # Это индекс control_inputs: 0..N-1 — кабины, последний слот N — общие входы.
    # У текущего VL80S CAB1=0, общий слот=1 (контракт R1).
    _integer(cab, "cab", 0, 0x7fffffff)
    _integer(control_id, "control_id", 0, 0xffff)
    _priority(priority)
    payload = struct.pack(">iiHdb", vehicle, cab, control_id, _float32(value), priority)
    return make_uncompressed_frame(STYPE_SEND_VEHICLE_CONTROL_COMMAND, payload)

def make_get_vehicle_signals(vehicle: int, compression_allowed: bool = False) -> bytes:
    _vehicle(vehicle)
    if not isinstance(compression_allowed, bool):
        raise TypeError("compression_allowed must be bool")
    # Сохраняем смысл поля: False -> 0. В закреплённом сервере условие передачи
    # в serialize инвертировано; обход не прячем в кодеке (см. README).
    payload = struct.pack(">ib", vehicle, 1 if compression_allowed else 0)
    return make_uncompressed_frame(STYPE_GET_VEHICLE_SIGNALS, payload)

def make_set_priority(vehicle: int, priority: int) -> bytes:
    _vehicle(vehicle)
    _priority(priority)
    payload = struct.pack(">ib", vehicle, priority)
    return make_uncompressed_frame(STYPE_SET_VEHICLE_CONTROL_PRIORITY, payload)

def parse_vehicle_signals_payload(payload: bytes, *,
                                  expected_vehicle: Optional[int] = None) -> tuple[int, List[float]]:
    """Decode the bounded hardware profile; Qt float destinations are binary32."""
    payload = _bytes(payload, "payload", MAX_PAYLOAD_BYTES)
    if len(payload) < 8:
        raise ValueError("vehicle-signal payload too short")

    vehicle, count = struct.unpack_from(">iI", payload, 0)
    _vehicle(vehicle)
    if expected_vehicle is not None:
        _vehicle(expected_vehicle)
        if vehicle != expected_vehicle:
            raise ValueError("feedback vehicle does not match requested vehicle")
    # Проверяем count и длину ДО распаковки/создания списка значений.
    if not 1 <= count <= MAX_SIGNALS:
        raise ValueError(f"signal count outside hardware profile [1, {MAX_SIGNALS}]")
    expected = 8 + count * 8
    if len(payload) != expected:
        raise ValueError(f"signal payload length mismatch: expected {expected}, got {len(payload)}")

    values = [_float32(value) for (value,) in struct.iter_unpack(">d", payload[8:])]
    return vehicle, values


def parse_vehicle_signals_frame(data: bytes, *,
                                expected_vehicle: Optional[int] = None) -> tuple[int, List[float]]:
    """Validate the envelope and type before decoding vehicle feedback."""
    frame = parse_uncompressed_frame(data)
    if frame.stype != STYPE_VEHICLE_SIGNALS:
        raise ValueError("expected STYPE_VEHICLE_SIGNALS (41)")
    return parse_vehicle_signals_payload(frame.payload, expected_vehicle=expected_vehicle)

def self_test() -> None:
    # Литералы вычислены по контракту, не являются дампом настоящего Qt/RRS.
    frames = {
        "GET": (make_get_vehicle_signals(7, False), "0000000f2800000000050000000700"),
        "CONTROL": (make_control(7, 0, 129, 3.0),
                    "0000001d1e000000001300000007000000000081400800000000000001"),
        "PRIORITY": (make_set_priority(7, CTRL_PRIORITY_FULL),
                     "0000000f2a00000000050000000702"),
    }
    for name, (actual, expected_hex) in frames.items():
        if actual != bytes.fromhex(expected_hex):
            raise AssertionError(f"{name} golden-vector mismatch")
        print(f"{name} frame: {actual.hex()}")
    feedback = bytes.fromhex(
        "0000002a2900000000200000000700000003"
        "3ff00000000000004000000000000000400c000000000000"
    )
    if parse_vehicle_signals_frame(feedback, expected_vehicle=7) != (7, [1.0, 2.0, 3.5]):
        raise AssertionError("feedback golden-vector mismatch")
    print("OK: reference vectors passed; actual Qt/RRS interoperability NOT tested here")

if __name__ == "__main__":
    self_test()
