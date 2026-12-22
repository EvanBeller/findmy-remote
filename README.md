# FindMy Remote

**A one-button remote that makes a lost iPhone ring, even on silent.**

<p align="center">
  <img src="images/remote.jpg" width="640" alt="The finished remote: a tapered black 3D-printed case with a metal button and lit green and blue status LEDs">
</p>

My mom kept losing her phone, usually while it was on silent. Finding it meant getting another device, signing in to Find My and picking the right phone. This remote replaces all of that with one physical button.

It is a solo project covering the electronics, firmware, cloud server and 3D-printed enclosure.

## How it works

```mermaid
flowchart LR
    A["Button press"] --> B["ESP32-C6"]
    B -->|"HTTPS over Wi-Fi"| C["Home Assistant<br>cloud server"]
    C -->|"iCloud"| D["iPhone rings"]
```

1. The ESP32 detects the press and sends an HTTPS request to a private webhook.
2. Home Assistant, running in Docker on an Oracle Cloud server, receives the request.
3. Its Apple iCloud integration plays the Find My sound on the phone.

Because the server is in the cloud, the remote does not depend on a computer at home being on.

## Features

- **One button:** no app to open and no password to remember.
- **Status lights:** green for power, blue for Wi-Fi and red for errors.
- **Battery powered:** two AAA cells, with an on/off switch reached through the back.
- **No credentials in the code:** Wi-Fi and webhook details are entered over USB and stored on the board.
- **Serviceable case:** a chassis holds the electronics inside a two-piece shell closed with three bolts.

## Four versions

| Version 1 | Version 2 | Version 3 | Version 4 |
|:---:|:---:|:---:|:---:|
| <img src="images/version-1.jpg" width="190" alt="Version 1, in a metal tin"> | <img src="images/version-2.jpg" width="190" alt="Version 2, a printed box, opened to show the wiring"> | <img src="images/version-3.jpg" width="190" alt="Version 3, with a flat tapered face"> | <img src="images/version-4.jpg" width="190" alt="Version 4, the long black remote"> |
| Candle tin | 3D-printed box | Cleaner shape | Long remote with an internal chassis |

The [development notes](docs/development.md) cover what failed along the way and how each problem was found.

## Build your own

| Step | Guide |
|---|---|
| 1. Set up the server and test that it can ring the phone | [Home Assistant](home-assistant/README.md) |
| 2. Gather the parts and wire the board | [Hardware](hardware/README.md) |
| 3. Load the settings and firmware | [Firmware](firmware/README.md) |
| 4. Print and assemble the case | [Enclosure](enclosure/README.md) |

Read the [security notes](SECURITY.md) before leaving the remote running permanently.

## Repository layout

```text
firmware/         Arduino sketches for the ESP32
home-assistant/   Server setup and example automation
hardware/         Parts list, pin map and wiring
enclosure/        Printable STL files, STEP models and earlier designs
docs/             Development notes
images/           Photos, CAD and early concept art
scripts/          Check for accidentally committed secrets
```

## Limitations

- The firmware encrypts its connection but does not verify the server's certificate. See [SECURITY.md](SECURITY.md).
- Wi-Fi stays connected while the remote is on. Sleep mode is not implemented, and battery life has not been measured.
- It relies on Home Assistant's iCloud integration, so the server's Apple sign-in must stay active.

## License

No license has been selected, so all rights are reserved. See [LICENSE-NOTICE.md](LICENSE-NOTICE.md).

This project is not affiliated with or endorsed by Apple.
