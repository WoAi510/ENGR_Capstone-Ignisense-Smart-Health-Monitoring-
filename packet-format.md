# LoRa packet format

Each wearable sends one fixed 14-byte packet about once per second. The packet holds raw values only. The base station makes every alert decision. Thresholds can change without reprogramming a wearable.

| Byte | Field | Notes |
| --- | --- | --- |
| 0 | Start byte | Always `0xA5` |
| 1 | Firefighter ID | 1 to 255 |
| 2 | Packet counter | Counts up and wraps at 255 |
| 3 | Flags | Bit 0 = fall flag |
| 4 | Fall count | Goes up by one per fall and never resets |
| 5 | Heart rate | BPM |
| 6-7 | Body temperature | °F x 10 |
| 8-9 | Ambient temperature | °F x 10 |
| 10 | Peak acceleration | g x 10 over the last second |
| 11-12 | Seconds without movement | |
| 13 | Checksum | Sum of bytes 0 to 12 mod 256 |

Multi-byte values are little-endian (low byte first). A reserved value in a field marks that sensor as failed.

## Checksum

The wearable adds up the first 13 bytes. It keeps the remainder after dividing by 256. Say the bytes add up to 714. Then the checksum is 202.

The receiver repeats the sum on every packet. A mismatch means the packet was damaged. The receiver throws it away.

## Rejected packets

`lora_packet.py` rejects a packet when any of these is wrong:

- length
- start byte
- firefighter ID (0 is invalid)
- checksum

A second table stores every raw packet. Rejected ones are kept there too.

## Falls

A lost packet could hide a fall. Three things guard against that:

1. The wearable repeats the fall flag for about 10 s. One fall shows up in about 8 packets.
2. The fall count is a backup. The next good packet shows that it went up.
3. The dashboard holds a fall on screen for 60 s.

## Receiver output

The receiver prints one line per packet. Each line gives the node and the sequence number. Next come heart rate and body temperature. Ambient temperature and peak g follow. The line ends with still time and the fall flag and count plus RSSI and loss percent.
