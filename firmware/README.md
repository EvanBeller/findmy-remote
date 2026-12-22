# Firmware

There are two Arduino sketches. The first stores your settings on the board, and the second runs the remote. Keeping them separate means the code never contains a password.

| Sketch | Purpose |
|---|---|
| [`SaveESP32WifiInfo`](SaveESP32WifiInfo/SaveESP32WifiInfo.ino) | Run once to save the Wi-Fi and webhook settings |
| [`FindMyRemote`](FindMyRemote/FindMyRemote.ino) | The program the remote runs |

## Setup

You need Arduino IDE 2 with Espressif's ESP32 board support, and a USB-C cable that carries data.

1. Select the **ESP32C6 Dev Module** board and enable **USB CDC On Boot** to see serial output over USB.
2. Upload `SaveESP32WifiInfo.ino`.
3. Open Serial Monitor at **115200 baud** with the line ending set to **New Line**.
4. Enter the 2.4 GHz Wi-Fi name, the Wi-Fi password and the full HTTPS webhook URL.
5. After `SUCCESS: All three values were saved.` appears, upload `FindMyRemote.ino`.

The settings are saved in the ESP32's flash memory, in the `findmy` Preferences namespace, under `ssid`, `wifi_pass` and `webhook`.

## Status lights

| Light | Meaning |
|---|---|
| Green | The firmware is running |
| Blue, blinking | Connecting to Wi-Fi |
| Blue, solid | Connected to Wi-Fi |
| Red | Missing settings, or a Wi-Fi, server or request error |

The red light clears after the next successful request.

## What happens on a press

1. The press is debounced for 50 ms. Presses within 3 seconds of the last request are ignored.
2. If Wi-Fi has dropped, the remote reconnects, waiting up to 15 seconds.
3. It checks that the server's name resolves and that port 443 accepts a connection.
4. It sends a `POST` request to the webhook, with a 12-second timeout.
5. Any 2xx response counts as success. This confirms that the server accepted the request, not that the phone rang.

## Troubleshooting

| Symptom | Things to check |
|---|---|
| Nothing in Serial Monitor | Try another USB cable, since some only charge. Check the USB CDC setting and baud rate. |
| Board restarts when Wi-Fi starts | Try a different USB port, cable or power source. |
| `HTTP status: -1` | The connection failed before the server replied. Check the URL and that the server is reachable. |
| Request succeeds but the phone is silent | Test the iCloud action in [Home Assistant](../home-assistant/README.md). |

Serial output includes the network name, local IP address and server name. Remove them before sharing a log.
