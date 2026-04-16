# Linphone SDK 5.4.4 - Setup & Compilation Guide

Complete guide for downloading, building, and deploying Linphone SDK 5.4.4 for both x86 (system) and ARM (TI AM5728 embedded device) architectures.

---

## Table of Contents

1. [Prerequisites](#prerequisites)
2. [Git Repository Setup](#git-repository-setup)
3. [System Build (x86 Host)](#system-build-x86-host)
4. [ARM Build (TI AM5728)](#arm-build-ti-am5728)
5. [ARM Toolchain Configuration](#arm-toolchain-configuration)
6. [Deployment & Verification](#deployment--verification)
7. [Safety & Backup Procedures](#safety--backup-procedures)
8. [Troubleshooting](#troubleshooting)

---

## Prerequisites

### For System Build (x86)
- CMake 3.10 or higher
- C/C++ compiler (gcc/g++)
- pkg-config
- Standard build tools (make, autoconf, etc.)

### For ARM Build (TI AM5728)
- TI Processor SDK Linux AM57xx v09_02_00_133 installed
- ARM toolchain configured from TI SDK
- Target rootfs accessible (typically `/media/user/rootfs`)
- SD card or NFS mount for ARM artifacts

### Directory Structure
```
linphone-sdk-5.4.4/
├── external/              # Third-party dependencies
│   ├── speex/
│   ├── mbedtls/
│   ├── libxml2/
│   ├── srtp/
│   └── ...
├── bctoolbox/
├── belr/
├── belle-sip/
├── ortp/
├── bzrtp/
├── mediastreamer2/
├── liblinphone/
├── build/                 # System build directory
├── am5728.toolchain.cmake # ARM cross-compile configuration
└── CMakeLists.txt
```

---

## Git Repository Setup

### Clone and Initialize

```bash
# Clone the Linphone SDK repository
git clone https://gitlab.linphone.org/BC/public/linphone-sdk.git
cd linphone-sdk

# Checkout version 5.4.4
git checkout 5.4.4

# Initialize all git submodules
git submodule update --init --recursive
```

### Handling Submodule Failures

If any modules fail during recursive initialization:

```bash
# Re-run the initialization to ensure all modules are properly updated
git submodule update --init --recursive

# Verify all modules are correctly initialized
git submodule status
```

All submodules should show a commit hash (no leading `-` or `+`), indicating they are properly initialized.

---

## System Build (x86 Host)

Build Linphone SDK for the host system (native x86 architecture).

### Step 1: Create Build Directory

```bash
cd linphone-sdk-5.4.4
mkdir -p build
cd build
```

### Step 2: Configure CMake

```bash
cmake .. \
  -DCMAKE_BUILD_TYPE=Release \
  -DENABLE_SHARED=OFF \
  -DENABLE_STATIC=ON \
  -DENABLE_TESTS=OFF \
  -DENABLE_TOOLS=OFF \
  -DENABLE_TUTORIALS=OFF \
  -DENABLE_DOC=OFF \
  -DENABLE_STRICT=OFF \
  -DENABLE_LIME=OFF \
  -DENABLE_X3DH=OFF \
  -DENABLE_E2EE=OFF \
  -DENABLE_DB_STORAGE=OFF \
  -DENABLE_MATROSKA=OFF \
  -DENABLE_WEBRTC_AEC=OFF \
  -DENABLE_VIDEO=OFF \
  -DENABLE_OPENH264=OFF \
  -DENABLE_VPX=OFF \
  -DENABLE_G729=OFF \
  -DENABLE_UNIT_TESTS=OFF \
  -DENABLE_EXAMPLES=OFF
```

### Step 3: Compile

```bash
# Use all available CPU cores for faster compilation
make -j$(nproc)
```

### Step 4: Install

```bash
# Install to system default location (requires sudo)
make install
```

After installation, verify that libraries are installed in `/usr/local/lib`:

```bash
ls -la /usr/local/lib/liblinphone*
```

---

## ARM Build (TI AM5728)

Cross-compile Linphone SDK for ARM architecture (TI AM5728 embedded processor).

### Prerequisites for ARM Build

1. **Source TI SDK environment setup:**
   ```bash
   source ~/ti-processor-sdk-linux-am57xx-evm-09_02_00_133/linux-devkit/environment-setup-armv7at2hf-neon-oe-linux-gnueabi
   ```

2. **Backup existing libraries on target rootfs:**
   ```bash
   # Mount SD card or navigate to rootfs
   cd /media/user/rootfs
   
   # Create backup of existing libraries (safety measure)
   sudo mkdir -p /media/user/rootfs/usr/local/lib.backup
   sudo cp -r /media/user/rootfs/usr/local/lib/* /media/user/rootfs/usr/local/lib.backup/
   ```

3. **Ensure target rootfs structure exists:**
   ```bash
   sudo mkdir -p /media/user/rootfs/usr/local/lib
   sudo mkdir -p /media/user/rootfs/usr/local/include
   ```

### Step 1: Build Dependencies (In Order)

Each dependency must be compiled and installed before proceeding to the next one.

#### 1.1 Speex Codec

```bash
cd external/speex
mkdir -p arm-build && cd arm-build

cmake .. \
  -DCMAKE_TOOLCHAIN_FILE=~/venkat/linphone-sdk-5.4.4/am5728.toolchain.cmake \
  -DCMAKE_INSTALL_PREFIX=/usr/local

make -j$(nproc)
sudo make DESTDIR=/media/user/rootfs install
```

#### 1.2 MbedTLS (Cryptography)

```bash
cd external/mbedtls
mkdir -p arm-build && cd arm-build

cmake .. \
  -DCMAKE_TOOLCHAIN_FILE=~/venkat/linphone-sdk-5.4.4/am5728.toolchain.cmake \
  -DCMAKE_INSTALL_PREFIX=/usr/local \
  -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
  -DENABLE_TESTING=OFF \
  -DENABLE_PROGRAMS=OFF

make -j$(nproc)
sudo make DESTDIR=/media/user/rootfs install
```

#### 1.3 LibXML2 (XML Parsing)

```bash
cd external/libxml2
mkdir -p arm-build && cd arm-build

cmake .. \
  -DCMAKE_TOOLCHAIN_FILE=~/venkat/linphone-sdk-5.4.4/am5728.toolchain.cmake \
  -DCMAKE_INSTALL_PREFIX=/usr/local

make -j$(nproc)
sudo make DESTDIR=/media/user/rootfs install
```

#### 1.4 SRTP (Secure Real-Time Protocol)

```bash
cd external/srtp
mkdir -p arm-build && cd arm-build

cmake .. \
  -DCMAKE_TOOLCHAIN_FILE=~/venkat/linphone-sdk-5.4.4/am5728.toolchain.cmake \
  -DCMAKE_INSTALL_PREFIX=/usr/local \
  -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
  -DENABLE_SHARED=OFF

make -j$(nproc)
sudo make DESTDIR=/media/user/rootfs install
```

#### 1.5 BCUnit (Testing Framework)

```bash
cd bcunit
mkdir -p arm-build && cd arm-build

cmake .. \
  -DCMAKE_TOOLCHAIN_FILE=~/venkat/linphone-sdk-5.4.4/am5728.toolchain.cmake \
  -DCMAKE_INSTALL_PREFIX=/usr/local

make -j$(nproc)
sudo make DESTDIR=/media/user/rootfs install
```

#### 1.6 BcToolbox (Utility Library)

```bash
cd bctoolbox
mkdir -p arm-build && cd arm-build

cmake .. \
  -DCMAKE_TOOLCHAIN_FILE=~/venkat/linphone-sdk-5.4.4/am5728.toolchain.cmake \
  -DCMAKE_INSTALL_PREFIX=/usr/local \
  -DCMAKE_PREFIX_PATH=/media/user/rootfs/usr/local \
  -DENABLE_MBEDTLS=ON \
  -DENABLE_POLARSSL=OFF \
  -DENABLE_TESTS_COMPONENT=ON

make -j$(nproc)
sudo make DESTDIR=/media/user/rootfs install
```

#### 1.7 BELR (Language Recognition)

```bash
cd belr
mkdir -p arm-build && cd arm-build

cmake .. \
  -DCMAKE_TOOLCHAIN_FILE=~/venkat/linphone-sdk-5.4.4/am5728.toolchain.cmake \
  -DCMAKE_INSTALL_PREFIX=/usr/local \
  -DCMAKE_PREFIX_PATH=/media/user/rootfs/usr/local \
  -DENABLE_STATIC=OFF \
  -DENABLE_TESTS=OFF \
  -DENABLE_TESTS_COMPONENT=OFF \
  -DENABLE_UNIT_TESTS=OFF

make -j$(nproc)
sudo make DESTDIR=/media/user/rootfs install
```

#### 1.8 Belle-SIP (Session Initiation Protocol)

```bash
cd belle-sip
mkdir -p arm-build && cd arm-build

cmake .. \
  -DCMAKE_TOOLCHAIN_FILE=../../am5728.toolchain.cmake \
  -DCMAKE_INSTALL_PREFIX=/usr/local \
  -DENABLE_TESTS=OFF \
  -DBUILD_TESTING=OFF \
  -DENABLE_TESTS_COMPONENT=OFF \
  -DENABLE_UNIT_TESTS=OFF

make -j$(nproc)
sudo make DESTDIR=/media/user/rootfs install
```

#### 1.9 ORTP (Real-Time Transport Protocol)

```bash
cd ortp
mkdir -p arm-build && cd arm-build

cmake .. \
  -DCMAKE_TOOLCHAIN_FILE=~/venkat/linphone-sdk-5.4.4/am5728.toolchain.cmake \
  -DCMAKE_INSTALL_PREFIX=/usr/local \
  -DCMAKE_PREFIX_PATH=/media/user/rootfs/usr/local \
  -DENABLE_TESTS=OFF \
  -DENABLE_TESTS_COMPONENT=OFF \
  -DENABLE_UNIT_TESTS=OFF

make -j$(nproc)
sudo make DESTDIR=/media/user/rootfs install
```

#### 1.10 BZRTP (Zfone Real-Time Protocol)

```bash
cd bzrtp
mkdir -p arm-build && cd arm-build

cmake .. \
  -DCMAKE_TOOLCHAIN_FILE=~/venkat/linphone-sdk-5.4.4/am5728.toolchain.cmake \
  -DCMAKE_INSTALL_PREFIX=/usr/local \
  -DCMAKE_PREFIX_PATH=/media/user/rootfs/usr/local \
  -DENABLE_STATIC=OFF \
  -DENABLE_TESTS=OFF

make -j$(nproc)
sudo make DESTDIR=/media/user/rootfs install
```

#### 1.11 MediaStreamer2 (Media Processing)

```bash
cd mediastreamer2
mkdir -p arm-build && cd arm-build

cmake .. \
  -DCMAKE_TOOLCHAIN_FILE=/home/user/venkat/linphone-sdk-5.4.4/am5728.toolchain.cmake \
  -DCMAKE_INSTALL_PREFIX=/usr/local \
  -DCMAKE_PREFIX_PATH=/media/user/rootfs/usr/local \
  -DENABLE_SHARED=ON \
  -DENABLE_UNIT_TESTS=OFF \
  -DENABLE_VIDEO=OFF

make -j$(nproc)
sudo make DESTDIR=/media/user/rootfs install
```

#### 1.12 LibLinphone (Core Engine)

```bash
cd liblinphone
mkdir -p arm-build && cd arm-build

cmake .. \
  -DCMAKE_TOOLCHAIN_FILE=~/venkat/linphone-sdk-5.4.4/am5728.toolchain.cmake \
  -DCMAKE_INSTALL_PREFIX=/usr/local \
  -DPYTHON_EXECUTABLE=/usr/bin/python3 \
  -DCMAKE_PREFIX_PATH=/media/user/rootfs/usr/local \
  -DENABLE_ADVANCED_IM=NO \
  -DENABLE_DB_STORAGE=NO \
  -DENABLE_LIME_X3DH=NO \
  -DENABLE_VIDEO=NO \
  -DENABLE_VCARD=NO \
  -DENABLE_CXX_WRAPPER=NO \
  -DENABLE_UNIT_TESTS=OFF \
  -DENABLE_QRCODE=OFF \
  -DENABLE_XERCESC=ON

make -j$(nproc)
sudo make DESTDIR=/media/user/rootfs install
```

### Step 2: Verify ARM Compilation

After all dependencies are compiled and installed, verify that all required libraries are present:

```bash
ls -la /media/user/rootfs/usr/local/lib/
```

Check that the following libraries exist:
- `liblinphone.so*`
- `libmediastreamer.so*`
- `libortp.so*`
- `libbellesip.so*`
- `libbcutilbox.so*`
- `libsrtp.so*`
- `libmbedtls.so*`
- `libspeex.so*`
- `libxml2.so*`

---

## ARM Toolchain Configuration

### am5728.toolchain.cmake

This CMake toolchain file configures the cross-compilation environment for the TI AM5728 processor.

**Location:** `linphone-sdk-5.4.4/am5728.toolchain.cmake`

**Key Settings:**

| Setting | Value | Purpose |
|---------|-------|---------|
| `CMAKE_SYSTEM_NAME` | Linux | Target OS |
| `CMAKE_SYSTEM_PROCESSOR` | arm | Target CPU architecture |
| `CMAKE_C_COMPILER` | arm-oe-linux-gnueabi-gcc | ARM C compiler path |
| `CMAKE_CXX_COMPILER` | arm-oe-linux-gnueabi-g++ | ARM C++ compiler path |
| `CMAKE_SYSROOT` | TI SDK sysroot path | Root filesystem for linking |
| `TARGET_ROOTFS` | /media/user/rootfs | Deployment target root |
| `ARCH_FLAGS` | -march=armv7-a -mfpu=neon -mfloat-abi=hard | ARM-specific optimizations |

**Architecture Flags Explanation:**
- `-march=armv7-a`: ARMv7-A instruction set
- `-marm`: 32-bit ARM mode (not Thumb)
- `-mfpu=neon`: NEON SIMD support
- `-mfloat-abi=hard`: Hardware floating-point ABI

---

## Deployment & Verification

### Verify Dynamic Dependencies

After ARM compilation, check which libraries are required by the compiled binaries:

```bash
# Set up toolchain environment
source ~/ti-processor-sdk-linux-am57xx-evm-09_02_00_133/linux-devkit/environment-setup-armv7at2hf-neon-oe-linux-gnueabi

# Check dependencies for liblinphone
/home/user/ti-processor-sdk-linux-am57xx-evm-09_02_00_133/linux-devkit/sysroots/x86_64-arago-linux/usr/bin/arm-oe-linux-gnueabi/arm-oe-linux-gnueabi-readelf -d /media/user/rootfs/home/root/ciws/linphone | grep NEEDED
```

This shows all dynamic libraries that linphone depends on, which must be present on the target device.

### Copy to Target Device

If using an SD card:

```bash
# Ensure SD card is mounted
mount /media/user/rootfs

# Verify libraries are present
ls -la /media/user/rootfs/usr/local/lib/ | grep liblinphone

# Unmount when complete
umount /media/user/rootfs
```

If using NFS:

```bash
# Libraries are already in the NFS mount point
# No additional copying required
```

---

## Safety & Backup Procedures

### Before ARM Compilation

**Always create backups of existing libraries on the target rootfs:**

```bash
# Create backup directory
sudo mkdir -p /media/user/rootfs/usr/local/lib.backup

# Backup existing libraries
sudo cp -r /media/user/rootfs/usr/local/lib/* /media/user/rootfs/usr/local/lib.backup/

# Create backup of include files
sudo mkdir -p /media/user/rootfs/usr/local/include.backup
sudo cp -r /media/user/rootfs/usr/local/include/* /media/user/rootfs/usr/local/include.backup/
```

### Rollback Procedure

If compilation fails or introduces issues on the target device:

```bash
# Restore from backup
sudo rm -rf /media/user/rootfs/usr/local/lib
sudo cp -r /media/user/rootfs/usr/local/lib.backup /media/user/rootfs/usr/local/lib

sudo rm -rf /media/user/rootfs/usr/local/include
sudo cp -r /media/user/rootfs/usr/local/include.backup /media/user/rootfs/usr/local/include
```

### Verify Installation

After deployment, verify that:

1. **All libraries are present** on the target system
2. **No symbol conflicts** exist between old and new versions
3. **Application starts without missing library errors**
4. **System logs show no segmentation faults**

---

## Troubleshooting

### CMake Configuration Issues

**Problem:** `Could not find Linphone_DIR` or missing dependencies

**Solution:**
```bash
# Ensure CMAKE_PREFIX_PATH includes the correct rootfs
cmake .. -DCMAKE_PREFIX_PATH=/media/user/rootfs/usr/local ...

# Manually check that libraries exist
ls /media/user/rootfs/usr/local/lib/
```

### Compiler Errors

**Problem:** Undefined reference to symbols in compiled libraries

**Solution:**
1. Verify the toolchain file paths are correct
2. Ensure all dependencies are compiled in the correct order
3. Check that `CMAKE_FIND_ROOT_PATH` includes target rootfs:
   ```bash
   cmake .. -DCMAKE_FIND_ROOT_PATH=/media/user/rootfs/usr/local ...
   ```

### Missing Libraries at Runtime

**Problem:** Application crashes with "cannot open shared object file"

**Solution:**
1. Verify library is installed on target device
2. Check library is executable: `file /media/user/rootfs/usr/local/lib/liblinphone.so*`
3. Use `readelf` to check for missing dependencies (see Deployment & Verification section)

### Submodule Update Issues

**Problem:** Submodules fail to initialize

**Solution:**
```bash
# Reset submodules to clean state
git submodule deinit --all -f
git submodule update --init --recursive

# Or manually update individual modules
cd external/speex
git checkout .
git pull origin master
```

---

## Additional Resources

- **Linphone SDK Documentation:** https://gitlab.linphone.org/BC/public/linphone-sdk
- **TI AM5728 Documentation:** https://www.ti.com/product/AM5728
- **CMake Toolchain Files:** https://cmake.org/cmake/help/latest/manual/cmake-toolchains.7.html

---

## Support

For issues specific to this project's modifications, see:
- `LINPHONE_SDK_CHANGES.md` - Modifications made to Linphone SDK
- `APPLICATION_CHANGES.md` - Application integration and recording/streaming setup
