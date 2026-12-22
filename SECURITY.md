# Security

This is a personal prototype. Review these points before running one permanently.

## Known limitation: certificate checking

The firmware calls `setInsecure()`, so traffic is encrypted but the server's identity is not verified. Someone able to intercept the connection could impersonate the server and learn the webhook URL. To fix this, replace `setInsecure()` with `setCACert()` and your server's root certificate, in both places it appears.

## Settings stored on the board

The Wi-Fi password and webhook URL are kept in the ESP32's flash memory without encryption. Anyone with physical access to the board could read them. Erase the flash before giving the board away.

## Protecting the webhook

- Use a long, random webhook ID and treat it like a password.
- Replace it if it ever appears in a screenshot, log, message or commit.
- Prefer a local-only webhook when the server is on the same network.
- Keep Home Assistant updated, and turn on multi-factor authentication if it is reachable from the internet.

## What not to commit

Wi-Fi details, webhook URLs, Apple account details, access tokens, SSH keys, server addresses, and Home Assistant logs, backups or configuration folders.

This script, which needs [ripgrep](https://github.com/BurntSushi/ripgrep), catches common mistakes but is no guarantee:

```bash
bash scripts/check-secrets.sh .
```
