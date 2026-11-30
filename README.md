
# Reliable UDP Communication Protocol Using ESP32

## Overview

An application-layer reliable communication protocol built
on top of UDP using two ESP32 microcontrollers and C++.

The project implements Stop-and-Wait ARQ to recover from
simulated data packet and acknowledgment losses while
evaluating the tradeoff between reliability, transmission
overhead, and completion time.

## Features

- Wireless ESP32-to-ESP32 communication
- Stop-and-Wait ARQ
- Packet sequence numbering
- Acknowledgment-based delivery confirmation
- Timeout-based retransmissions
- Duplicate packet detection
- Bounded retry mechanism
- Controlled DATA and ACK loss simulation
- Automated performance measurements

## Technologies

- C++
- ESP32-WROOM-32
- Arduino IDE
- Wi-Fi
- UDP Socket Programming

## System Architecture

The sender operates as a wireless access point, while
the receiver connects as a wireless station.

| Device | IP Address | UDP Port |
|---|---|---|
| Sender | 192.168.4.1 | 5006 |
| Receiver | 192.168.4.2 | 5005 |

Both devices communicate wirelessly without requiring
an external router or internet connection.

## Protocol Implementation

1. The sender transmits a packet with a sequence number.
2. The receiver processes the packet and returns an ACK.
3. The sender waits up to 1,000 milliseconds for the ACK.
4. If no matching ACK arrives, the packet is retransmitted.
5. Duplicate packets are acknowledged without being
   processed again.
6. After five unsuccessful transmission attempts, delivery
   is marked as unconfirmed.

## Experimental Methodology

Both implementations were evaluated using 100 original
messages with a 100 ms delay between successive messages.

- Every seventh data packet was deliberately discarded
  on its first reception.
- Every fifth newly received packet had its initial ACK
  withheld in the reliable implementation.

## Experimental Results

| Metric | Basic UDP | Reliable UDP |
|---|---:|---:|
| Original messages | 100 | 100 |
| Transmission attempts | 100 | 136 |
| Unique messages received | 86 | 100 |
| Missing messages | 14 | 0 |
| Simulated DATA losses | 14 | 14 |
| Simulated ACK losses | N/A | 20 |
| Retransmissions | 0 | 36 |
| Duplicates detected | N/A | 22 |
| Delivery rate | 86% | 100% |
| Completion time | 9.90 s | 54.79 s |

## Key Findings

- Improved observed packet delivery by 14 percentage points.
- Achieved 100% delivery under the tested loss conditions.
- Required 36% additional data transmission attempts.
- Demonstrated recovery from DATA and ACK losses.
- Demonstrated bounded retries during communication failure.

The increased completion time illustrates the tradeoff
between reliability and latency.

## Getting Started

### Hardware Requirements

- Two ESP32 development boards
- Two USB data cables
- Computer with Arduino IDE installed

### Setup

1. Clone or download this repository.
2. Install ESP32 board support in Arduino IDE.
3. Select ESP32 Dev Module as the target board.
4. Upload the sender sketch to the first ESP32.
5. Upload the corresponding receiver sketch to the second.
6. Open both Serial Monitors at 115200 baud.
7. Ensure the receiver connects to the sender's access point.
8. Observe packet transmissions and experimental statistics.

Use matching sender and receiver implementations when
testing basic or reliable UDP.

## Limitations

- Packet losses are simulated at the application layer.
- The reliable experiment includes additional ACK losses.
- Stop-and-Wait limits throughput to one outstanding packet.
- Persistent communication failures can exhaust the retry limit.
- Duplicate detection is limited to the most recently
  processed sequence number.
- Automatic sender startup may affect measurements if
  the receiver is not ready.

## Project Validation

The implementation was successfully demonstrated live,
including automatic packet transmission, acknowledgment
loss recovery, duplicate detection, and retransmission
behavior during receiver disconnection.

## Documentation

The repository includes experimental screenshots and
a project report containing performance measurements
and analysis.

## Author

Nathaniel Ebare

Computer Science — University of Houston

November 2026
