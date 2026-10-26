# Per-radio TCP modems

This development feature keeps the existing openHop modem wire protocol and
binds each TCP port to one physical SX1262. Routing, encryption, forwarding,
retry policy and radio-fabric decisions stay in openHop on the host.

## EtherMesh-Duo

The dedicated `ethermesh_duo` target is a Waveshare ESP32-P4-ETH carrier with
**two RAK13302 modules**. It is not the E22P EtherMesh-1W target.

| Board label | TCP port | Arduino P4 SPI host |
|---|---:|---|
| RF1 | 5055 | FSPI / SPI2 |
| RF2 | 5056 | HSPI / SPI3 |

Create two host modem-TCP entries using the **same IP address and different
ports**. Configure each radio's LoRa parameters through its own connection.
The modem does not forward packets between these ports or coordinate their
mesh roles. A transmit operation or CAD scan progresses cooperatively so it
does not wait for its entire radio airtime inside the command handler.

Each port has one client, its own frame parser and authenticated session.
A configured TCP token is shared by the listeners but authentication is
independent. Ethernet-only multi-radio operation does not discard that token.
A disconnect/replacement invalidates deferred work and replies from the old
connection; replies are never redirected to RF1. Unsolicited RX frames are
sent only to the authenticated endpoint for their originating radio.

USB/UART binary commands remain explicitly bound to the **primary radio
(index 0 / RF1)**. The wire protocol has no radio selector, so RF2 RX is not
broadcast to USB/UART. Do not attach a USB controller and a TCP controller to
the same physical radio unless their ownership is deliberately coordinated.
HTTP management and firmware updates remain device-wide.

## Status and port configuration

- The served root and stats pages show separate radio endpoints, readiness,
  configuration, counters and clients.
- Authenticated `GET /api/radios` returns one entry per configured radio.
- Multi-radio `/api/stats` adds `radios`; legacy `radio` and `counters` fields
  remain primary-radio projections, not sums.
- Fixed board ports are shown read-only. Conflicting scalar-port writes are
  rejected rather than saved as an ineffective setting. Older saved single
  ports cannot move RF1 to RF2's port.
- A radio failing initialization does not make the other radio's counters
  disappear or prevent network management from starting. Readiness is not
  proof of RF sensitivity, legal output power or dual-radio coexistence.

## Adding another carrier

The shared runtime does not test for EtherMesh-Duo or interpret the strings
`RF1` and `RF2`. See:

- `firmware/include/board_config.h`: trailing optional `radios` and
  `radio_count`, plus `RadioDescriptor`.
- `firmware/include/radio_layout.h`: bounded layout validation and legacy
  one-radio adapter.
- `firmware/include/boards/ethermesh_duo.h`: a complete two-radio declaration.

Declare an immutable hardware policy per radio and a `RadioDescriptor` list
containing label, hardware pointer, TCP port and SPI-bus selection. The array
index is the stable radio ID. Assign the list to the device `BOARD.radios`
and its length to `BOARD.radio_count`. Reuse one implementation of the radio
operations; do not add a second command switch for each product.

Boards without a list retain their existing one-radio adapter and configurable
primary port. The current bound is four radios, not four SPI controllers.
Shared SPI requires identical bus pins and separate chip selects and control
lines; it does not mean rebinding the same hardware peripheral to different
pins. P4 FSPI/HSPI constructor IDs are Arduino aliases, not ESP-IDF SPI host
enum values. Follow the actual MCU/framework's supported buses.

The current multi-port backend is ESP32 networking with SX1262 radios. This
is a reusable carrier architecture, **not** automatic support for arbitrary
transceiver families, additional USB interfaces, or multiple W5100S ports.
Keep board power, TCXO, FEM, reset/IRQ, TX ceiling and gain policy in the board
hardware declarations. Existing positional board initializers must retain
their field order; optional extensions belong at the end.

## Build profiles

From `firmware/`:

```bash
pio run -e ethermesh_duo       # pre-v3 P4 SDK profile
pio run -e ethermesh_duo_v3    # production P4 SDK profile (3.1..3.99)
```

Use the profile matching the actual silicon. Literal P4 revision 3.0 is not
covered by these stock SDK profiles. See [P4 silicon profiles](p4-silicon.md).
A source environment does not automatically add a board to the published
browser flasher. App-only updates require compatible bootloader/partitions;
factory installation and recovery are separate operations.

## Hardware commissioning remains separate

The GPIO tuples in this development target were retained from the earlier
user-supplied Duo schematic. The available PCB-editor screenshot does not
provide a complete named netlist, so the current carrier copper has not been
independently reverified. Confirm the carrier revision, connector orientation,
each fitted module's revision/power variant/band, and the actual supply paths
before flashing or transmitting.

For the referenced RAK13302 circuit, ANT_SW enables tied SKY66122 CSD/CPS;
DIO2 controls CTX automatically. ANT_SW is **not** the separate PA boost-supply
enable and must not inherit E22P power-hold behavior. The candidate follows
the existing RAK3401/reference firmware's 1.8 V DIO3 TCXO, 140 mA SX1262
current limit, boosted RX and checked bit-0 patch at register `0x08B5`.
Those settings are source policy, not physical Duo validation.

RAK's published VD connector pin table and schematic disagree on power-pin
assignments. Do not wire the carrier from the old power-pin notes or silently
substitute another pin number. Resolve the exact populated module and power
entry against its schematic/BOM or manufacturer confirmation.

A `power_dbm` value of 22 is **SX1262 drive**, not legal antenna output; the
external PA can produce approximately 30 dBm. Check supply headroom, antenna
or suitable load, regulatory limits, temperature and mutual-radio isolation.
Two independent software endpoints do not prove that colocated radios can
transmit and receive simultaneously without desense.

References:
- [RAK13302 VD datasheet](https://docs.rakwireless.com/product-categories/wisblock/rak13302/datasheet-vd)
- [RAK13302 VD schematic](https://images.docs.rakwireless.com/wisblock/rak13302/datasheet/rak13302-schematic-vd.svg)
