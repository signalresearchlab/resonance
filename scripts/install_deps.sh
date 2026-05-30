#!/bin/bash
# Install all dependencies for Resonance

set -e

echo "=== Resonance Dependency Installer ==="

# Update package list
sudo apt-get update

# Core dependencies
echo "Installing core dependencies..."
sudo apt-get install -y \
    build-essential \
    cmake \
    git \
    wget \
    libfftw3-dev \
    libfftw3-single3 \
    libsamplerate0-dev \
    libliquid-dev \
    librtlsdr-dev \
    libhackrf-dev \
    libusb-1.0-0-dev \
    libsoapysdr-dev \
    libpulse-dev \
    libsndfile1-dev

# Optional: Install liquid-dsp from source if not available
if ! pkg-config --exists liquid-dsp; then
    echo "Installing liquid-dsp from source..."
    cd /tmp
    git clone https://github.com/jgaeddert/liquid-dsp.git
    cd liquid-dsp
    ./bootstrap.sh
    ./configure
    make -j$(nproc)
    sudo make install
    sudo ldconfig
    cd -
fi

# Optional: Install fftw3 from source if needed
if ! pkg-config --exists fftw3f; then
    echo "Installing fftw3 from source..."
    cd /tmp
    wget http://www.fftw.org/fftw-3.3.10.tar.gz
    tar -xzf fftw-3.3.10.tar.gz
    cd fftw-3.3.10
    ./configure --enable-float --enable-shared
    make -j$(nproc)
    sudo make install
    sudo ldconfig
    cd -
fi

echo "=== Dependencies installed successfully! ==="
echo "You can now build Resonance with:"
echo "  mkdir build && cd build"
echo "  cmake .. && make"
