# Home Assistant

Home Assistant receives the request from the remote and asks iCloud to ring the phone. Get this part working first, because everything else depends on it.

## Setup

1. Install Home Assistant. This project ran it in Docker, first on a Mac and then on an Oracle Cloud Ubuntu server.
2. Give it an HTTPS address that the remote can reach.
3. Turn on **Find My iPhone** on the phone.
4. Add the **Apple iCloud** integration and sign in.
5. Run the `icloud.play_sound` action by hand and confirm that the phone rings.
6. Create an automation from [`automation.example.yaml`](automation.example.yaml), replacing each `REPLACE_...` value.
7. Test the webhook from a computer:

```bash
curl -X POST "https://YOUR_HOST/api/webhook/<WEBHOOK_ID>"
```

When this makes the phone ring, use the same URL to set up the [firmware](../firmware/README.md).

## Notes

- **The webhook ID works like a password.** Make it long and random, and never commit it.
- **The device name must match exactly.** An error such as `No device with name ...` means the name differs from the one iCloud reports.
- **Local use:** the example sets `local_only: false` because the server is in the cloud. If the server is on the same network as the remote, use `true`.
- Home Assistant changes over time, so check the example against the documentation for your version.
