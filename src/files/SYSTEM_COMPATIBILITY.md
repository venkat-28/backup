# System Compatibility & Build Requirements

Tested and verified configuration for building Linphone SDK 5.4.4 with ACB application for ARM (TI AM5728) target.

---

## Quick Summary

| Component | Version | Status |
|-----------|---------|--------|
| **Ubuntu** | 22.04.5 LTS (Jammy) | ✅ Tested |
| **Kernel** | 6.8.0-94-generic | ✅ Tested |
| **Architecture** | x86_64 (host) → ARMv7 (target) | ✅ Tested |
| **GCC/G++** | 11.4.0 | ✅ Tested |
| **CMake** | 3.22.1 | ✅ Tested |
| **Qt** | 5.15.3 | ✅ Tested |
| **Python3** | 3.10.12 | ✅ Tested |
| **TI SDK** | 09_02_00_133 | ✅ Tested |
| **ARM Toolchain** | arm-oe-linux-gnueabi (GCC 11.4.0) | ✅ Tested |

---

## Host System Specifications

### Operating System

```
OS:      Ubuntu 22.04.5 LTS (Jammy Jellyfish)
Kernel:  6.8.0-94-generic
Arch:    x86_64
```

**Why this version?**
- Ubuntu 22.04 LTS: Long-term support (until April 2027)
- Kernel 6.8: Recent, stable
- x86_64: 64-bit host for faster compilation

---

## Build Tools

### C/C++ Compiler

```
GCC/G++: 11.4.0 (Ubuntu 11.4.0-1ubuntu1~22.04.3)
```

**Required for:**
- Compiling Linphone SDK (host build)
- Cross-compiling to ARM
- Building application

**Install (if missing):**
```bash
sudo apt-get update
sudo apt-get install build-essential
```

### CMake

```
CMake:   3.22.1
```

**Required for:**
- Linphone SDK configuration
- Project build system

**Minimum version:** 3.10
**Tested version:** 3.22.1

**Install (if missing):**
```bash
sudo apt-get install cmake
```

### Make

```
GNU Make: 4.3
```

**Required for:**
- Building compiled objects
- Standard build process

**Install (if missing):**
```bash
sudo apt-get install make
```

### Git

```
Git: 2.34.1
```

**Required for:**
- Cloning Linphone SDK repository
- Managing submodules

**Install (if missing):**
```bash
sudo apt-get install git
```

---

## Qt Framework

```
Qt Version:  5.15.3
QMake:       3.1
Location:    /usr/lib/x86_64-linux-gnu
```

**Required modules (all present):**
- Qt5Core ✅
- Qt5Gui ✅
- Qt5Widgets ✅
- Qt5Quick ✅
- Qt5QuickWidgets ✅

**Required for:**
- Building ACB application
- UI (Numpad tab, Settings, Record Settings)
- Signal/slot mechanism for recording

**Install (if missing):**
```bash
sudo apt-get install qt5-default qtbase5-dev qtdeclarative5-dev
```

---

## Python

```
Python3: 3.10.12
Path:    /usr/bin/python3
```

**Required for:**
- Linphone SDK build scripts
- Some build configuration tools

**Install (if missing):**
```bash
sudo apt-get install python3 python3-dev
```

---

## TI Processor SDK

```
SDK:          ti-processor-sdk-linux-am57xx-evm-09_02_00_133
Location:     ~/ti-processor-sdk-linux-am57xx-evm-09_02_00_133/
Toolchain:    arm-oe-linux-gnueabi (GCC 11.4.0)
Target Arch:  ARMv7-A (AM5728)
```

### ARM Toolchain Details

```
Compiler:     arm-oe-linux-gnueabi-gcc (GCC) 11.4.0
C++:          arm-oe-linux-gnueabi-g++
Architecture: ARMv7-A with NEON
FPU:          Hard float (mfloat-abi=hard)
Flags:        -march=armv7-a -mfpu=neon -mfloat-abi=hard
```

**Location:** `~/ti-processor-sdk-linux-am57xx-evm-09_02_00_133/linux-devkit/sysroots/`

**Sysroots available:**
- `armv7at2hf-neon-oe-linux-gnueabi` (Target ARM filesystem)
- `x86_64-arago-linux` (Host build tools)

### Environment Setup

**Source before ARM compilation:**

```bash
source ~/ti-processor-sdk-linux-am57xx-evm-09_02_00_133/linux-devkit/environment-setup-armv7at2hf-neon-oe-linux-gnueabi
```

**This sets:**
```
ARCH=arm
CROSS_COMPILE=arm-oe-linux-gnueabi-
CC=arm-oe-linux-gnueabi-gcc
CXX=arm-oe-linux-gnueabi-g++
```

---

## Build Paths

### Linphone SDK

```
Location: ~/venkat/linphone-sdk-5.4.4/
Contains:
  ├─ external/          (speex, mbedtls, libxml2, srtp, etc.)
  ├─ bctoolbox/         (utility library)
  ├─ mediastreamer2/    (WITH MSPipeSink filter modifications)
  ├─ liblinphone/       (core Linphone library)
  ├─ ortp/              (RTP protocol)
  ├─ belle-sip/         (SIP signaling)
  ├─ belr/              (language recognition)
  ├─ bzrtp/             (ZRTP encryption)
  └─ am5728.toolchain.cmake (ARM cross-compile configuration)
```

### Application Source

```
Location: ~/venkat/src_current_release/arm_working_source_code/src/
Contains:
  ├─ ciws_core.cpp/h    (Core recording logic)
  ├─ linphone.pro       (Qt build configuration)
  ├─ numpad.ui/cpp      (Radio button UI)
  ├─ record_settings.cpp (IP/port configuration UI)
  ├─ config.json        (Application configuration)
  ├─ .acb               (Linphone core configuration)
  └─ forwarder          (External streaming process)
```

### Compiled Libraries (After Build)

**System build output:**
```
~/venkat/linphone-sdk-5.4.4/build/lib/
```

**ARM build output (to be copied to target):**
```
/media/user/rootfs/usr/local/lib/
  ├─ liblinphone.so*
  ├─ libmediastreamer2.so*
  ├─ libmediastreamer_voip.so*
  ├─ libmediastreamer_base.so*
  ├─ libortp.so*
  ├─ libbellesip.so*
  ├─ libbelr.so*
  ├─ libbzrtp.so*
  ├─ libbctoolbox.so*
  ├─ libsrtp.so*
  ├─ libmbedtls.so*
  ├─ libmbedcrypto.so*
  ├─ libspeex.so*
  └─ (other dependencies)
```

---

## System Resources

### Hardware (Minimum Recommended)

```
CPU:        x86_64 (multi-core recommended for faster builds)
RAM:        4GB minimum, 8GB recommended
Disk:       20GB free (SDK + source + builds)
```

**Note:** TI SDK is large (~2-3 GB), Linphone SDK builds can take 1-2 hours on single core.

### Verified System

```
Model:      Standard development workstation
CPU Cores:  4+ cores at 2.0+ GHz
RAM:        8GB+
Disk:       SSD with 30GB+ free space
```

---

## Compatibility Verification Checklist

Before starting the build, verify:

### ✅ Host System Ready

```bash
# Check Ubuntu version
lsb_release -a

# Check kernel
uname -r

# Check compilers
gcc --version
g++ --version

# Check CMake
cmake --version

# Check Qt
qmake --version

# Check Python3
python3 --version
```

### ✅ TI SDK Configured

```bash
# Check SDK exists
ls ~/ti-processor-sdk-linux-am57xx-evm-09_02_00_133/

# Source environment
source ~/ti-processor-sdk-linux-am57xx-evm-09_02_00_133/linux-devkit/environment-setup-armv7at2hf-neon-oe-linux-gnueabi

# Check ARM toolchain
arm-oe-linux-gnueabi-gcc --version
```

### ✅ Linphone SDK Ready

```bash
# Check SDK repository
cd ~/venkat/linphone-sdk-5.4.4/
git status

# Check submodules
git submodule status
```

### ✅ Application Source Ready

```bash
# Check application source
ls ~/venkat/src_current_release/arm_working_source_code/src/

# Check configuration files
cat ~/venkat/src_current_release/arm_working_source_code/src/config.json
cat ~/venkat/src_current_release/arm_working_source_code/src/.acb
```

---

## Known Compatibility Notes

### Compatible Versions

| Component | Tested Version | Notes |
|-----------|----------------|-------|
| Ubuntu | 22.04.5 LTS | LTS version, long support |
| GCC | 11.4.0 | Standard for Ubuntu 22.04 |
| CMake | 3.22.1 | ≥3.10 required |
| Qt | 5.15.3 | Qt5 (not Qt6) required |
| Python | 3.10.12 | 3.8+ works |
| TI SDK | 09_02_00_133 | AM5728 specific |

### Not Tested

- ❌ Ubuntu 20.04 or earlier (may work, not verified)
- ❌ Ubuntu 24.04 (newer, may have compatibility issues)
- ❌ Qt6 (requires code changes)
- ❌ Other ARM targets (only AM5728 tested)
- ❌ macOS or Windows (this guide is Linux-specific)

---

## Build Prerequisites Check

**Run this command to verify everything:**

```bash
echo "Checking build prerequisites..." && \
gcc --version | grep gcc && \
g++ --version | grep g++ && \
cmake --version | grep cmake && \
make --version | grep Make && \
git --version | grep git && \
qmake --version && \
python3 --version && \
echo "All checks passed! Ready to build."
```

**Expected output:**
```
gcc (Ubuntu 11.4.0...) 11.4.0
g++ (Ubuntu 11.4.0...) 11.4.0
cmake version 3.22.1
GNU Make 4.3
git version 2.34.1
QMake version 3.1
Python 3.10.12
All checks passed! Ready to build.
```

---

## Common Installation Issues

### Issue 1: Qt Not Found

**Problem:** `qmake: command not found`

**Solution:**
```bash
sudo apt-get install qtbase5-dev qt5-qmake
which qmake
```

### Issue 2: CMake Too Old

**Problem:** `CMake 3.22.1 is required`

**Solution:**
```bash
# Current version is sufficient (3.22.1)
# If older, upgrade:
sudo apt-get install cmake
```

### Issue 3: TI SDK Not Found

**Problem:** `No such file or directory: ~/ti-processor-sdk-linux-am57xx-evm-09_02_00_133`

**Solution:**
```bash
# Download from TI website or verify installation
ls ~/ti-processor-sdk-linux-am57xx-evm-09_02_00_133/
# Should show: bin, board-support, configs, documentation, etc.
```

### Issue 4: ARM Toolchain Not Available

**Problem:** `arm-oe-linux-gnueabi-gcc: command not found`

**Solution:**
```bash
# Must source environment first
source ~/ti-processor-sdk-linux-am57xx-evm-09_02_00_133/linux-devkit/environment-setup-armv7at2hf-neon-oe-linux-gnueabi
arm-oe-linux-gnueabi-gcc --version
```

---

## Next Steps

Once verified, proceed with:

1. **Build Linphone SDK (System):** See `README.md` - System Build section
2. **Build Linphone SDK (ARM):** See `README.md` - ARM Build section
3. **Build Application:** 
   ```bash
   cd ~/venkat/src_current_release/arm_working_source_code/src/
   qmake linphone.pro
   make
   ```
4. **Deploy to target:** Copy binary and dependencies to AM5728 device

---

## Summary

This system is **fully compatible** and **production-ready** for:
- ✅ Linphone SDK 5.4.4 compilation
- ✅ ARM cross-compilation for AM5728
- ✅ ACB application build
- ✅ Call recording with pipe streaming

All components are tested and verified working together.
