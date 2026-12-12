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

Loops are sample-exact: every track is exactly as long as the take (or a whole number of bars with *Quantize*, recording continues to the next bar line instead of padding with silence), and the wrap point is cross-faded against the audio recorded just before the start, so there is no gap or click at the seam, also with trim, half/double speed and reverse.

## Your own guitar impulse responses (IR)
Drag a `.wav` / `.aif` / `.flac` cabinet IR onto the plug-in window, or right-click the **Cab** pedal -> *Load IR file*. The file is copied into the IR library folder (it then appears in the same menu), the first 1.5 s are used, stereo is mixed to mono and the tail is faded out. The IR is remembered with the session.

## Phone remote (footswitch / controller in the phone's browser)
Turn on **DAW tab -> PHONE REMOTE**. The plug-in shows an address like `http://192.168.1.20:8765` and a 4-digit PIN. Open that address in the phone's browser (Safari / Chrome), enter the PIN, and add it to the home screen if you like.

From the phone you get: big on/off pads for every pedal, preset previous / next and a preset list, the looper (REC / PLAY / DUB cycle pad, STOP, 30 track rows with state and mute) and 8 macro faders.

How the phone and the computer connect (a website cannot talk Bluetooth to a plug-in, so the link is a local network):
- same Wi-Fi, or
- the phone's personal hotspot (the PC joins it), or
- **Bluetooth tethering** (Android: Bluetooth tethering; iPhone: Personal Hotspot over Bluetooth) - the PC then gets a network over Bluetooth.

If the page does not open: check that the phone is on the same network as the PC (not mobile data, and not a guest Wi-Fi with client isolation), try each address the plug-in lists (virtual adapters such as VPN / VirtualBox show up too), and open `http://ADDRESS:8765/ping` - it must answer `noir remote ok`. The plug-in shows a "requests received" counter: if it stays 0, the phone is not reaching the PC (usually the firewall or the wrong network).

Windows asks once to allow the app through the firewall (private networks). Nothing is reachable until the switch is on, every request needs the PIN, and traffic stays inside your local network.

## Build it yourself
Fork the repo and push: GitHub Actions builds both installers (Actions tab -> latest run -> Artifacts, or the Releases page).
