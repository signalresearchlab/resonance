#!/bin/bash
# Example: Direction finding with multiple RTL-SDR dongles

echo "=== Resonance Direction Finding Example ==="
echo "Using 4 antennas on KrakenSDR or 4x RTL-SDR"
echo ""

# Method 1: Using KrakenSDR (5-channel coherent receiver)
if command -v krakensdr &> /dev/null; then
    echo "Using KrakenSDR..."
    krakensdr -f 144.390e6 -g 20 - | \
        resonance doa music --antennas 5 --frequency 144.390e6 --plot
fi

# Method 2: Using 4 separate RTL-SDR dongles (requires synchronization)
echo ""
echo "Alternative: Using 4x RTL-SDR (requires external clock sync)"
echo "Command: rtl_sdr -f 144.390e6 -g 20 -d 0 - | ..."

# Method 3: Simulated DOA for testing
echo ""
echo "Simulated DOA demonstration:"
echo "Signal from 145 degrees"
python3 -c "
import numpy as np
import sys
# Generate simulated IQ data with 145° angle
# ... (simulation code)
" | resonance doa music -a 4 -f 144.390e6 -p -v
