# Noir Guitar

Minimal guitar amp + effects chain. VST3 plugin and standalone app for Windows (x64) and macOS.

Signal chain: Gate → Drive (tube-screamer style) → Amp (2 triode stages, tone stack, presence) → Cab (3 voicings or your own IR) → Delay (tape ping-pong) → Reverb → Output.

Plug the guitar into input 1 of any audio interface.

## Download (latest version)

| System | Direct link |
|---|---|
| **Windows** (x64, VST3 + standalone) | [NoirGuitar-Setup.exe](https://github.com/BenjaminPT/noir-guitar/releases/latest/download/NoirGuitar-Setup.exe) |
| **macOS** (Apple Silicon + Intel, VST3 + AU + app) | [NoirGuitar-macOS.pkg](https://github.com/BenjaminPT/noir-guitar/releases/latest/download/NoirGuitar-macOS.pkg) |

All versions: [Releases](https://github.com/BenjaminPT/noir-guitar/releases).

- Windows: VST3 goes to `C:\Program Files\Common Files\VST3\`, the standalone app appears in the Start menu.
- macOS: VST3 to `/Library/Audio/Plug-Ins/VST3`, AU to `/Library/Audio/Plug-Ins/Components`, app to `/Applications`. The package is not notarized: right-click the .pkg -> Open the first time.

A new release is built automatically on every push to `main`.

## Multi-track looper
Up to 30 independent tracks, up to 20 s each, looping until stopped. Drag the handles at both ends of a waveform to trim, double-click a waveform to reset the trim, mouse wheel scrolls the track list.

## Phone remote (footswitch / controller in the phone's browser)
Turn on **DAW tab -> PHONE REMOTE**. The plug-in shows an address like `http://192.168.1.20:8765` and a 4-digit PIN. Open that address in the phone's browser (Safari / Chrome), enter the PIN, and add it to the home screen if you like.

From the phone you get: big on/off pads for every pedal, preset previous / next and a preset list, the looper (REC / PLAY / DUB cycle pad, STOP, 30 track rows with state and mute) and 8 macro faders.

How the phone and the computer connect (a website cannot talk Bluetooth to a plug-in, so the link is a local network):
- same Wi-Fi, or
- the phone's personal hotspot (the PC joins it), or
- **Bluetooth tethering** (Android: Bluetooth tethering; iPhone: Personal Hotspot over Bluetooth) - the PC then gets a network over Bluetooth.

Windows asks once to allow the app through the firewall (private networks). Nothing is reachable until the switch is on, every request needs the PIN, and traffic stays inside your local network.

## Build it yourself
Fork the repo and push: GitHub Actions builds both installers (Actions tab -> latest run -> Artifacts, or the Releases page).
