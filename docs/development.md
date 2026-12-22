# Development notes

Built between August and December 2026.

## Approach

A single press depends on a button, a battery, Wi-Fi, a server, iCloud and the phone. Each part was tested alone before being connected to the next, so a failure pointed to one place.

1. **Phone:** ring it directly from Home Assistant.
2. **Webhook:** ring it with a `curl` request from a Mac.
3. **Button:** read presses on the ESP32 with no network involved.
4. **Battery:** check voltage and polarity, then repeat the button test on batteries.
5. **Wi-Fi and HTTPS:** connect the board and send the request.
6. **Everything:** press the button and hear the phone ring.

## Problems and fixes

| Problem | What it turned out to be | Result |
|---|---|---|
| Home Assistant could not ring the phone | Find My was off, and the device name did not match | Turned it on and corrected the name |
| No serial output from the board | USB cable and board settings were both suspects | A cable that carries data made the board appear |
| Board restarted when Wi-Fi turned on | It ran normally from another USB power source, which pointed to power delivery | Changed the source. The exact cause was not measured |
| HTTPS request returned `-1` | The connection failed before the server answered | Later requests succeeded. The exact cause was not recorded |
| Remote depended on a computer being on | Home Assistant was running on a Mac | Moved it to a cloud server |
| First printed case did not fit | Wrong hole pattern, tight battery pocket and no path for the wires | Redesigned around the measured parts |

## Enclosure

| Version | Design | Notes |
|---|---|---|
| 1 | Candle tin | Had trouble staying connected to Wi-Fi |
| 2 | 3D-printed box | First printed case |
| 3 | Flat, tapered face | Cleaner shape |
| 4 | Long remote with a chassis inside a two-piece shell | Current version |

These numbers describe the physical remotes. The CAD files have their own numbering, so chassis V4 and shell V7 are separate design revisions.

Early [concept art](../images/concepts) explored the shape. Those images are illustrations and do not show the real remote or its dimensions.

## Design choices

- **Home Assistant** already supports iCloud, so the ESP32 never handles an Apple account.
- **A development board** provides Wi-Fi and USB without a custom circuit board. The tradeoff is size and power use.
- **A cloud server** keeps the remote independent of any computer at home. The tradeoff is a public address that has to be secured.

## Next steps

- Verify the server's certificate in the firmware.
- Add sleep mode, then measure battery life.
- Measure the time from press to ring, and the success rate over many presses.
- Draw a full schematic with resistor values.

## Use of AI tools

AI tools assisted with some of the code, CAD and documentation. The concept, assembly, soldering, server setup, testing and design decisions are my own work.
