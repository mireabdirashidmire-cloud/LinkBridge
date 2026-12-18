# LINK Bridge 0.1.0 • ESP32 bench preview

Electrominds Engineering • EM-LINK

This experimental library replaces the standalone LinkTest sketch for the next bench test. The original Phase 1 firmware was physically verified on ESP32-S3. This library needs its own hardware verification. Use one board, one browser tab and an external LED on a trusted LAN.

## First run

1. Use Espressif ESP32 core 3.3.12 with classic ESP32 or ESP32-S3. This release includes precompiled binaries for these two targets only. Other chips and core versions are unverified. Install LinkBridge from Library Manager when listed, or install the tagged ZIP via Sketch → Include Library → Add .ZIP Library.
2. Open File → Examples → LinkBridge → BasicLED. Select your board and port. For native USB on S3, enable USB CDC on boot if necessary.
3. With USB disconnected, connect GPIO 4 through a 330 Ω resistor to the LED anode. Connect the cathode to GND. Confirm GPIO 4 is free on your board.
4. Upload and open Serial Monitor at 115200 baud with Newline. Reset. Enter the 2.4 GHz network name and password on separate lines. If credentials are wrong, reset to retry. Keep the serial log private.
5. In desktop Chrome on the same LAN, open https://em-link-test.electrominds.workers.dev/ and enter the printed IP and latest test key. Allow local network access when prompted. The key changes after a restart or detected Wi-Fi reconnection.
6. Connect and check the LED remains off. Press LED on and LED off twice. Verify with your eyes. The reported state is software state.
7. Turn it on again. Click Disconnect, then leave the board running. The page stops polling immediately. After about 30 seconds without authenticated commands the helper should turn the LED off. Reconnect and check status. Try a wrong key and check the board rejects it.
8. Repeat with CustomLED to exercise both callback styles. Record results separately for each board. No keys or passwords in logs shared with others.

## API

Create one global LinkBridge instance. Register commands before begin. Check the boolean return values for configuration errors.

- digitalOutput(label, pin) reserves ON and OFF for one active-high LED, starts LOW and switches LOW on a detected session loss. Use a safe output GPIO. The library cannot identify board-specific wiring conflicts.
- on(command, callback) registers a named function or lambda. Up to 16 total actions including helper actions. Use 1–32 uppercase letters, digits or underscores. STATUS and INFO are reserved. Duplicate registrations return false. Keep callbacks short.
- setState(bool) sets the value returned to the LED test page for custom ON and OFF handlers. It does not write GPIO.
- begin(name) accepts a printable ASCII name of 1–40 characters excluding semicolon and vertical bar. Same limit for labels. It uses an already connected Wi-Fi station or prompts through Serial. Success means configuration accepted. Call update frequently to complete connection.
- update() services the serial prompts, Wi-Fi state, HTTP requests and session timeout. Port 80 must be available. HTTP handling can block. This is not a real-time safety controller.
- getIP() returns the current served address. connected() means a valid command arrived within 30 seconds. Browser background throttling can expire a session.
- onDisconnect(callback) runs once when an active session expires or Wi-Fi loss is detected. Custom outputs require their own shutdown code.

## Scope and limits

The existing page sends STATUS, ON and OFF only. CustomLED also registers RESET_LED as an example for a future client. The page has no custom command selector or INFO display yet. Signed INFO returns library version, device name and output label. A custom action returns ACK when its callback returns, without independently verifying the hardware.

The temporary protocol uses a single outstanding five-second challenge and HMAC-SHA256 signed requests and replies over unencrypted HTTP. Local traffic is visible. Keep the key private and use only on a trusted network. No permanent pairing, telemetry, remote access or cloud relay. Never use this preview to operate motors, locks, mains loads or safety equipment.

