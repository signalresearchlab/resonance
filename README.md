# Resonance - Advanced DSP Toolkit for Software Defined Radio

[![CI](https://github.com/yourusername/resonance/actions/workflows/ci.yml/badge.svg)](https://github.com/yourusername/resonance/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Version](https://img.shields.io/badge/version-0.1.0-blue.svg)](https://github.com/yourusername/resonance)

**Resonance** is a powerful command-line DSP tool for Software Defined Radio (SDR) that goes beyond traditional tools like `csdr` by adding advanced features including direction finding, AI-based noise reduction, and comprehensive digital mode decoding.

## ✨ Features

- **🎛️ Complete DSP Pipeline** - All standard modulation/demodulation, filtering, and conversion
- **📍 Direction Finding** - MUSIC, ESPRIT, and TDOA algorithms for transmitter location
- **🤖 AI-Powered** - Neural network noise reduction and modulation classification
- **📡 Hardware Integration** - Direct support for RTL-SDR, HackRF, Pluto, LimeSDR, and more
- **📊 Real-time Visualization** - Terminal-based waterfall, spectrum, constellation diagrams
- **🔍 Signal Intelligence** - Modulation classification, RF fingerprinting, cyclostationary analysis
- **📻 Digital Modes** - APRS, ADS-B, AIS, POCSAG, DMR, P25, and 30+ others
- **🌐 Network Streaming** - UDP, TCP, WebSocket, Icecast output

## 🚀 Quick Start

### Installation

```bash
# Clone repository
git clone https://github.com/yourusername/resonance.git
cd resonance

# Install dependencies
./scripts/install_deps.sh

# Build
./scripts/build.sh

# Install
sudo cmake --build build --target install
