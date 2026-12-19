# rrs-vl80-tcp-probe — Stage 6.15N.5.1

Important correction from RRS author:

- do **not** claim whole vehicle HARDWARE priority on connect;
- each sent command contains `priority=HARDWARE`, so only touched controls are displaced;
- on clean cockpit shutdown issue a whole-vehicle reset to `FULL`.

Vehicle selection:
- `vehicle_idx` is available only after simulator start;
- select the needed PE in Viewer and read its index on F9;
- the index remains stable until the server is shut down;
- for VL80S target the **leading section only**.

Example:

```text
rrs-vl80-tcp-probe --vehicle 7 --set 124=1 --set 128=2 --set 129=1
```

Feedback:
- 10 Hz / 100 ms;
- uncompressed response requested;
- one request in flight maximum.
