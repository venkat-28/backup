# Linphone SDK 5.4.4 - Modifications for Call Recording & Audio Streaming

This document describes all modifications made to Linphone SDK 5.4.4 to support audio streaming to named pipes for real-time call recording and conference recording without filling device storage with large WAV files.

---

## Table of Contents

1. [Overview & Architecture](#overview--architecture)
2. [bctoolbox Changes](#bctoolbox-changes)
3. [mediastreamer2 Changes](#mediastreamer2-changes)
   - [Modified Files](#modified-files)
   - [New Files](#new-files)
4. [Integration Flow](#integration-flow)
5. [Deep Dive: Why Pipe Sink?](#deep-dive-why-pipe-sink)
6. [Testing & Verification](#testing--verification)

---

## Overview & Architecture

### Problem Statement

Recording calls using the standard Linphone API (`MS_FILE_REC_ID` filter) writes complete WAV files to disk:
- Single call recording: PCM data + WAV header → `/recordings/call_TIMESTAMP.wav`
- Conference call recording: Mixed audio + WAV header → `/recordings/conf_TIMESTAMP.wav`
- **Issue**: Long calls (8+ hours) create very large files (500MB+) that can fill embedded device storage

### Solution: Named Pipe Streaming

Instead of writing to WAV files, audio samples are streamed to a **named pipe** (FIFO):
- Linphone SDK writes raw PCM audio to pipe (no file headers)
- Separate forwarder process reads from pipe in real-time
- Forwarder streams audio via UDP to external service (cloud storage, analysis server, etc.)
- Device storage remains clean - no large files

### Architecture Diagram

```
┌──────────────────────────────────────────────────────────────────┐
│                        Linphone Core                              │
│  ┌────────────────────────────────────────────────────────────┐  │
│  │                   Audio Processing Pipeline                │  │
│  │                                                             │  │
│  │  Microphone → [Encoder] → [Mixer] → [Filter Chain]        │  │
│  │  Network ←  [Decoder] ← [Mixer] ← [Filter Chain]         │  │
│  │                            │                               │  │
│  │                            ▼                               │  │
│  │                    ┌──────────────┐                        │  │
│  │                    │ MSPipeSink   │ (NEW FILTER)           │  │
│  │                    │   Filter     │                        │  │
│  │                    └──────┬───────┘                        │  │
│  └──────────────────────────┼────────────────────────────────┘  │
└─────────────────────────────┼──────────────────────────────────┘
                              │
                    ┌─────────┴──────────┐
                    │ Named Pipe (FIFO)  │
                    │  /tmp/call.pipe    │
                    └─────────┬──────────┘
                              │
                    ┌─────────▼──────────┐
                    │   Forwarder        │
                    │   Process          │
                    │                    │
                    │ (Reads from pipe)  │
                    │ (Streams via UDP)  │
                    └────────────────────┘
                              │
                    ┌─────────▼──────────┐
                    │  UDP Stream        │
                    │  (Cloud/Service)   │
                    └────────────────────┘
```

---

## bctoolbox Changes

### File: `bctoolbox/cmake/FindMbedTLS.cmake`

**Location:** `/bctoolbox/cmake/FindMbedTLS.cmake`

**Number of Changes:** 3 lines modified

---

### Change 1: String Comparison Fix (Line 60)

**Before:**
```cmake
if (MbedTLS_VERSION EQUAL "MbedTLS_VERSION-NOTFOUND")
```

**After:**
```cmake
if (MbedTLS_VERSION STREQUAL "MbedTLS_VERSION-NOTFOUND")
```

**Why This Change:**

The original code uses `EQUAL` operator, which performs **numeric comparison**. However, `"MbedTLS_VERSION-NOTFOUND"` is a **string**, not a number.

- `EQUAL`: Compares two values as integers → `"MbedTLS_VERSION-NOTFOUND"` cannot be converted to integer → comparison always fails
- `STREQUAL`: Compares two values as strings → Correctly identifies when MbedTLS version property is not found

**Impact on Build:**

When cross-compiling for ARM, CMake cannot always detect the MbedTLS version property from the target. With the bug:
- The version detection fails silently
- CMake assumes MbedTLS version is 3 (default)
- But the actual installed version might be different
- This can cause incompatibility issues with DTLS-SRTP support detection

**After Fix:**

- CMake correctly identifies when version is not found
- Properly sets `DTLS_SRTP_AVAILABLE ON` flag
- Build system can make correct choices about encryption support

---

### Change 2: Comment Typo Fix (Line 65)

**Before:**
```cmake
# We are building mbedTLS, we have DTLS-SRTP support
```

**After:**
```cmake
# We are building mbedtls, we have DTLS-SRTP support
```

**Why This Change:**

Standardizes project naming convention. The official project name is **mbedtls** (lowercase), not "mbedTLS".

**Impact:** Purely cosmetic - improves code readability and consistency with official naming.

---

### Change 3: Target Properties Setting (Line 141)

**Before:**
```cmake
set(MbedCrypto_TARGET mbedcrypto)

# (no version property set)
```

**After:**
```cmake
set(MbedCrypto_TARGET mbedcrypto)
set_target_properties(mbedtls PROPERTIES VERSION ${MbedTLS_VERSION})
```

**Why This Change:**

During ARM cross-compilation, the mbedtls CMake target is created but may not have the VERSION property set. This causes:

1. **Missing version information** for dependent packages
2. **Incompatible library loading** at runtime
3. **DTLS-SRTP negotiation failures** in secure calls

**Solution:**

Explicitly set the `VERSION` property on the mbedtls target using the detected version. This ensures:
- Consistent version information across the build
- Correct target linking in downstream packages
- Proper DTLS-SRTP capabilities reported

**Impact on Recording:**

While not directly related to pipe streaming, this fix ensures that when you enable encryption for call recording (SRTP), the correct mbedtls version is linked, preventing segmentation faults or security failures.

---

## mediastreamer2 Changes

MediaStreamer2 is the media processing library in Linphone responsible for:
- Audio encoding/decoding
- Filter chain setup (microphone → network, network → speaker)
- File recording (historically via `MS_FILE_REC_ID` filter)

Our changes add a **new filter type** (`MS_PIPE_SINK_ID`) that writes audio to named pipes instead of files.

---

## Modified Files

### 1. File: `include/mediastreamer2/allfilters.h`

**Location:** `/mediastreamer2/include/mediastreamer2/allfilters.h`

**Change Type:** Enum extension

---

**Before:**
```c
typedef enum MSFilterId {
    MS_SMFF_RECORDER_ID,
    MS_SMFF_PLAYER_ID,
    MS_BAUDOT_GENERATOR_ID,
    MS_BAUDOT_DETECTOR_ID
} MSFilterId;
```

**After:**
```c
typedef enum MSFilterId {
    MS_SMFF_RECORDER_ID,
    MS_SMFF_PLAYER_ID,
    MS_BAUDOT_GENERATOR_ID,
    MS_BAUDOT_DETECTOR_ID,
    MS_PIPE_SINK_ID
} MSFilterId;
```

**Why This Change:**

MSFilterId is an enumeration that identifies all available filters in mediastreamer2. When creating a filter, you pass an ID:

```c
MSFilter *filter = ms_factory_create_filter(factory, MS_PIPE_SINK_ID);
```

Without registering `MS_PIPE_SINK_ID`, the filter factory cannot find the pipe sink implementation.

**How It Works:**

1. Define the ID in the enum (this change)
2. Register the filter descriptor with that ID (done in mspipesink.c)
3. Application code can now create the filter by ID

**Impact on Recording:**

When application sets recording path to something ending in `.pipe`:
1. audiostream.c detects `.pipe` extension
2. Requests creation of filter with `MS_PIPE_SINK_ID`
3. Filter factory looks up this ID in the enum
4. Factory finds and instantiates the pipe sink filter
5. Audio samples are written to the named pipe

---

### 2. File: `include/mediastreamer2/msmediaplayer.h`

**Location:** `/mediastreamer2/include/mediastreamer2/msmediaplayer.h`

**Change Type:** Enum extension for file format support

---

**Before:**
```c
typedef enum { 
    MS_FILE_FORMAT_UNKNOWN, 
    MS_FILE_FORMAT_WAVE, 
    MS_FILE_FORMAT_MATROSKA, 
    MS_FILE_FORMAT_SMFF 
} MSFileFormat;
```

**After:**
```c
typedef enum { 
    MS_FILE_FORMAT_UNKNOWN, 
    MS_FILE_FORMAT_WAVE, 
    MS_FILE_FORMAT_MATROSKA, 
    MS_FILE_FORMAT_SMFF, 
    MS_FILE_FORMAT_PIPE 
} MSFileFormat;
```

**Why This Change:**

`MSFileFormat` is used by MediaStreamer2 to detect what type of file/output format is being used:
- `MS_FILE_FORMAT_WAVE`: `.wav` files → use `MS_FILE_REC_ID` filter
- `MS_FILE_FORMAT_MATROSKA`: `.mkv` files → use matroska recorder
- `MS_FILE_FORMAT_PIPE`: `.pipe` files → use `MS_PIPE_SINK_ID` filter (NEW)

When recording code needs to detect the output format, it checks the file extension and maps it to this enum.

**Example Usage:**

In `audioconference.c`, when you pass path `/tmp/call.pipe`:
```c
if (ms_path_ends_with(path, ".pipe")) {
    // Detected: MS_FILE_FORMAT_PIPE
    ep->recorder = ms_factory_create_filter(factory, MS_PIPE_SINK_ID);
}
```

**Impact on Recording:**

This allows the system to differentiate between:
- Regular file recording (WAV) → File grows on disk
- Pipe streaming (PIPE) → Real-time forwarding to external service

---

### 3. File: `src/CMakeLists.txt`

**Location:** `/mediastreamer2/src/CMakeLists.txt`

**Change Type:** Build system configuration

---

**Before:**
```cmake
set(VOIP_SOURCE_FILES_C
    audiofilters/l16.c
    audiofilters/msfileplayer.c
    audiofilters/msfilerec.c
    audiofilters/asyncrw.c
    # ... more files
)
```

**After:**
```cmake
set(VOIP_SOURCE_FILES_C
    audiofilters/l16.c
    audiofilters/msfileplayer.c
    audiofilters/msfilerec.c
    audiofilters/mspipesink.c
    audiofilters/asyncrw.c
    # ... more files
)
```

**Why This Change:**

`CMakeLists.txt` tells CMake which source files to compile into the mediastreamer2 library. The new `mspipesink.c` file contains the pipe sink filter implementation (~400 lines of code).

Without adding it to the source list:
- The file is never compiled
- The pipe sink filter is never built into the library
- Filter creation fails at runtime

**Impact on Build:**

When you compile mediastreamer2 for ARM:
1. CMake reads CMakeLists.txt
2. Includes mspipesink.c in compilation
3. Object file is linked into libmediastreamer2.so
4. Pipe sink filter becomes available at runtime

---

### 4. File: `src/Makefile.am`

**Location:** `/mediastreamer2/src/Makefile.am`

**Change Type:** Autotools build configuration (alternative to CMake)

---

**Before:**
```makefile
libmediastreamer_voip_la_SOURCES+=  audiofilters/alaw.c \
                                    audiofilters/msgenericplc.c \
                                    audiofilters/msfileplayer.c \
                                    audiofilters/msfilerec.c \
                                    audiofilters/asyncrw.c \
                                    audiofilters/asyncrw.h \
                                    # ... more files
```

**After:**
```makefile
libmediastreamer_voip_la_SOURCES+=  audiofilters/alaw.c \
                                    audiofilters/msgenericplc.c \
                                    audiofilters/msfileplayer.c \
                                    audiofilters/msfilerec.c \
                                    audiofilters/mspipesink.c \
                                    audiofilters/asyncrw.c \
                                    audiofilters/asyncrw.h \
                                    # ... more files
```

**Why This Change:**

`Makefile.am` is the build configuration file for **Autotools** (GNU build system alternative to CMake).

The SDK provides two build options:
- **CMake** (modern, preferred for cross-compilation)
- **Autotools** (legacy, still supported)

Both build systems must include the same source files. This change ensures that if Autotools is used instead of CMake, the pipe sink filter is still compiled.

**Impact on Build:**

Ensures compatibility with both build systems. If someone compiles mediastreamer2 using `./configure && make`, the pipe sink is still included.

---

### 5. File: `src/voip/audioconference.c`

**Location:** `/mediastreamer2/src/voip/audioconference.c`

**Change Type:** Conference recording setup

---

#### Change 5a: Pipe Format Support in Recorder Creation

**Before:**
```c
MSAudioEndpoint *ms_audio_endpoint_new_recorder(MSFactory *factory, const char *path) {
    // ...
    if (ms_path_ends_with(path, ".matroska")) {
        ep->recorder = ms_factory_create_filter(factory, MS_MATROSKA_RECORDER_ID);
        ms_filter_call_method(ep->recorder, MS_FILTER_SET_INPUT_FMT, &pinfmt);
    } else if (ms_path_ends_with(path, ".wav")) {
        ep->recorder = ms_factory_create_filter(factory, MS_FILE_REC_ID);
    } else {
        ms_error("Unsupported audio file extension for path %s .", path);
        ms_audio_endpoint_destroy(ep);
        return NULL;
    }
}
```

**After:**
```c
MSAudioEndpoint *ms_audio_endpoint_new_recorder(MSFactory *factory, const char *path) {
    // ...
    if (ms_path_ends_with(path, ".matroska")) {
        ep->recorder = ms_factory_create_filter(factory, MS_MATROSKA_RECORDER_ID);
        ms_filter_call_method(ep->recorder, MS_FILTER_SET_INPUT_FMT, &pinfmt);
    } else if (ms_path_ends_with(path, ".wav")) {
        ep->recorder = ms_factory_create_filter(factory, MS_FILE_REC_ID);
    } else if (ms_path_ends_with(path, ".pipe")) {
        ep->recorder = ms_factory_create_filter(factory, MS_PIPE_SINK_ID);
    } else {
        ms_error("Unsupported audio file extension for path %s .", path);
        ms_audio_endpoint_destroy(ep);
        return NULL;
    }
}
```

**Why This Change:**

Conference recording uses `ms_audio_endpoint_new_recorder()` to create the recording endpoint. This function:
1. Examines the output path
2. Determines the file format from the extension
3. Creates the appropriate filter

With this change, when the application passes a path ending in `.pipe`:
- The function detects the `.pipe` extension
- Creates a pipe sink filter instead of a WAV recorder
- Conference audio is streamed to the named pipe

**How It Works:**

```c
// Application code:
char *recording_path = "/tmp/conference.pipe";
ep = ms_audio_endpoint_new_recorder(factory, recording_path);

// Inside the function:
if (ms_path_ends_with(recording_path, ".pipe")) {  // TRUE
    ep->recorder = ms_factory_create_filter(factory, MS_PIPE_SINK_ID);  // Create pipe sink
}
```

**Impact on Conference Recording:**

Enables conference recordings to be streamed via pipe instead of written to WAV files, solving the storage issue for long conferences.

---

#### Change 5b: Pipe Format in Playback (Error Handling)

**Before:**
```c
MSAudioEndpoint *ms_audio_endpoint_new_player(MSFactory *factory, const char *path) {
    // ...
    case MS_FILE_FORMAT_MATROSKA:
        // ... matroska playback
        break;
    case MS_FILE_FORMAT_UNKNOWN:
        break;
}
```

**After:**
```c
MSAudioEndpoint *ms_audio_endpoint_new_player(MSFactory *factory, const char *path) {
    // ...
    case MS_FILE_FORMAT_MATROSKA:
        // ... matroska playback
        break;
    case MS_FILE_FORMAT_PIPE:
        /* Pipe is write-only sink — playback not supported */
        ms_error("ms_audio_endpoint_new_player: pipe format does not support playback.");
        ms_audio_endpoint_destroy(ep);
        return NULL;
    case MS_FILE_FORMAT_UNKNOWN:
        break;
}
```

**Why This Change:**

Named pipes are **write-only sinks** - they are designed to stream data OUT, not read data IN.

If someone tries to:
```c
ep = ms_audio_endpoint_new_player(factory, "/tmp/call.pipe");  // WRONG!
```

The function should gracefully fail with a clear error message instead of crashing or hanging.

**Impact:**

Prevents misuse of pipes for playback. Users get a clear error message guiding them to use pipes only for recording/streaming.

---

### 6. File: `src/voip/audiostream.c`

**Location:** `/mediastreamer2/src/voip/audiostream.c`

**Change Type:** Single-call recording setup

---

#### Change 6a: Automatic Pipe Sink Detection

**Before:**
```c
static void setup_recorder(AudioStream *stream, int sample_rate, int nchannels) {
    int val = 0;
    int pin = 1;
    MSAudioMixerCtl mctl = {0};

    stream->recorder = ms_factory_create_filter(stream->ms.factory, MS_FILE_REC_ID);
    stream->recorder_mixer = ms_factory_create_filter(stream->ms.factory, MS_AUDIO_MIXER_ID);
    // ... rest of setup
}
```

**After:**
```c
static void setup_recorder(AudioStream *stream, int sample_rate, int nchannels) {
    int val = 0;
    int pin = 1;
    MSAudioMixerCtl mctl = {0};
    MSFilterId recorder_id = MS_FILE_REC_ID;

    if (stream->recorder_file && ms_path_ends_with(stream->recorder_file, ".pipe")) {
        recorder_id = MS_PIPE_SINK_ID;
    }

    stream->recorder = ms_factory_create_filter(stream->ms.factory, recorder_id);
    stream->recorder_mixer = ms_factory_create_filter(stream->ms.factory, MS_AUDIO_MIXER_ID);
    // ... rest of setup
}
```

**Why This Change:**

`setup_recorder()` is called to initialize audio recording for a **single call** (not conference). The original code always creates a `MS_FILE_REC_ID` filter (WAV file recorder).

With this change:
1. Check if the recording file path ends with `.pipe`
2. If yes, use `MS_PIPE_SINK_ID` (pipe sink filter)
3. If no, use `MS_FILE_REC_ID` (standard WAV recorder)

This allows single calls to be recorded to either:
- Regular WAV files: `/recordings/call_2024_03_25.wav`
- Streaming pipes: `/tmp/call.pipe`

**How It Works:**

```c
// Application sets recording path
audio_stream_set_recording_file(stream, "/tmp/call.pipe");

// During setup, the function detects .pipe extension
if (ms_path_ends_with(stream->recorder_file, ".pipe")) {  // TRUE
    recorder_id = MS_PIPE_SINK_ID;  // Use pipe sink filter
}
stream->recorder = ms_factory_create_filter(stream->ms.factory, recorder_id);
```

**Impact on Single Call Recording:**

Single calls can now be streamed to pipes instead of written to files, providing the same storage efficiency as conference pipe streaming.

---

#### Change 6b: Unified Recording Method Calls

**Before:**
```c
void audio_stream_record(AudioStream *st, const char *name) {
    if (ms_filter_get_id(st->soundwrite) == MS_FILE_REC_ID) {
        ms_filter_call_method_noarg(st->soundwrite, MS_FILE_REC_CLOSE);
        ms_filter_call_method(st->soundwrite, MS_FILE_REC_OPEN, (void *)name);
        ms_filter_call_method_noarg(st->soundwrite, MS_FILE_REC_START);
    } else {
        ms_error("Cannot record file: the stream hasn't been started with"
                 " audio_stream_start_with_files");
    }
}
```

**After:**
```c
void audio_stream_record(AudioStream *st, const char *name) {
    MSFilterId id = ms_filter_get_id(st->soundwrite);
    if (id == MS_FILE_REC_ID || id == MS_PIPE_SINK_ID) {
        ms_filter_call_method_noarg(st->soundwrite, MS_RECORDER_CLOSE);
        ms_filter_call_method(st->soundwrite, MS_RECORDER_OPEN, (void *)name);
        ms_filter_call_method_noarg(st->soundwrite, MS_RECORDER_START);
    } else {
        ms_error("Cannot record file: the stream hasn't been started with"
                 " audio_stream_start_with_files");
    }
}
```

**Why This Change:**

The original code only handles `MS_FILE_REC_ID` filter. When pipe sink is used, the condition fails and recording never starts.

The fix:
1. Check if filter is **either** `MS_FILE_REC_ID` **or** `MS_PIPE_SINK_ID`
2. Use generic method names: `MS_RECORDER_CLOSE`, `MS_RECORDER_OPEN`, `MS_RECORDER_START`
3. Both filters support these generic methods

**Why Generic Methods?**

MediaStreamer2 follows a pattern where different filters can support the same logical operations:
- Both WAV recorder and pipe sink need: OPEN, START, STOP, CLOSE
- Generic names allow code to work with multiple filter types
- Individual filters map these generic methods to their implementation

**How It Works:**

```c
// Both filters handle the same methods
MS_RECORDER_OPEN   → MS_FILE_REC_OPEN (for WAV) or MS_PIPE_SINK_OPEN (for pipe)
MS_RECORDER_CLOSE  → MS_FILE_REC_CLOSE (for WAV) or MS_PIPE_SINK_CLOSE (for pipe)
MS_RECORDER_START  → MS_FILE_REC_START (for WAV) or MS_PIPE_SINK_START (for pipe)
```

**Impact:**

Recording code becomes filter-agnostic. The same `audio_stream_record()` function works for both file and pipe recording without duplicating logic.

---

### 7. File: `src/voip/msmediaplayer.c`

**Location:** `/mediastreamer2/src/voip/msmediaplayer.c`

**Change Type:** Error handling for pipe playback

---

**Before:**
```c
bool_t ms_media_player_open(MSMediaPlayer *obj, const char *filepath) {
    switch(obj->file_format) {
        case MS_FILE_FORMAT_MATROSKA:
            // ... matroska handling
            break;
        case MS_FILE_FORMAT_UNKNOWN:
            ms_error("Cannot open %s. Unknown format", filepath);
            return FALSE;
    }
}
```

**After:**
```c
bool_t ms_media_player_open(MSMediaPlayer *obj, const char *filepath) {
    switch(obj->file_format) {
        case MS_FILE_FORMAT_MATROSKA:
            // ... matroska handling
            break;
        case MS_FILE_FORMAT_PIPE:
            ms_error("Cannot open %s. Pipe format does not support playback.", filepath);
            return FALSE;
        case MS_FILE_FORMAT_UNKNOWN:
            ms_error("Cannot open %s. Unknown format", filepath);
            return FALSE;
    }
}
```

**Why This Change:**

`ms_media_player_open()` is used for **playback** operations (playing audio files during a call). Named pipes are write-only, so playback is not supported.

If someone incorrectly tries:
```c
ms_media_player_open(player, "/tmp/stream.pipe");  // ERROR!
```

The function now provides a clear error message instead of failing ambiguously.

**Impact:**

Clear error messages guide developers to use pipes only for recording/streaming, never for playback.

---

### 8. File: `src/voip/msmediarecorder.c`

**Location:** `/mediastreamer2/src/voip/msmediarecorder.c`

**Change Type:** Full pipe sink integration for media recorder

---

#### Change 8a: Pipe Format Creation

**Before:**
```c
bool_t ms_media_recorder_open_2(MSMediaRecorder *obj, const char *filepath, bool_t overwrite) {
    switch(obj->file_format) {
        case MS_FILE_FORMAT_MATROSKA:
            // ... matroska creation
            break;
        case MS_FILE_FORMAT_UNKNOWN:
            ms_error("Cannot open %s. Unknown format", filepath);
            return FALSE;
    }
}
```

**After:**
```c
bool_t ms_media_recorder_open_2(MSMediaRecorder *obj, const char *filepath, bool_t overwrite) {
    switch(obj->file_format) {
        case MS_FILE_FORMAT_MATROSKA:
            // ... matroska creation
            break;
        case MS_FILE_FORMAT_PIPE:
            if (!ms_path_ends_with(filepath, ".pipe")) {
                ms_warning("ms_media_recorder_open(): Bad extension %s for pipe.", filepath);
            }
            if ((obj->recorder = ms_factory_create_filter(obj->factory, MS_PIPE_SINK_ID)) == NULL) {
                ms_error("Cannot create recorder for %s.", filepath);
                return FALSE;
            }
            break;
        case MS_FILE_FORMAT_UNKNOWN:
            ms_error("Cannot open %s. Unknown format", filepath);
            return FALSE;
    }
}
```

**Why This Change:**

`MSMediaRecorder` is a high-level recorder API used by applications. When opening a path for recording, it needs to create the appropriate filter.

With this change:
1. Detect `.pipe` extension
2. Create a `MS_PIPE_SINK_ID` filter (pipe sink)
3. Warn if extension doesn't match (for file path validation)
4. Return error if filter creation fails

**How It Works:**

```c
// Application creates recorder for pipe
ms_media_recorder_open_2(recorder, "/tmp/call.pipe", FALSE);

// Inside, it detects pipe format and creates pipe sink filter
if ((obj->recorder = ms_factory_create_filter(obj->factory, MS_PIPE_SINK_ID)) == NULL) {
    return FALSE;  // Error creating filter
}
```

**Impact:**

High-level recording API now supports pipe streaming without application code complexity.

---

#### Change 8b: Encoder Setup for Pipe Format

**Before:**
```c
static void _create_encoders(MSMediaRecorder *obj) {
    switch(obj->file_format) {
        case MS_FILE_FORMAT_MATROSKA:
            // ... matroska encoding setup
            break;
        case MS_FILE_FORMAT_UNKNOWN:
        case MS_FILE_FORMAT_WAVE:
            break;
    }
}
```

**After:**
```c
static void _create_encoders(MSMediaRecorder *obj) {
    switch(obj->file_format) {
        case MS_FILE_FORMAT_MATROSKA:
            // ... matroska encoding setup
            break;
        case MS_FILE_FORMAT_PIPE:
        case MS_FILE_FORMAT_UNKNOWN:
        case MS_FILE_FORMAT_WAVE:
            break;
    }
}
```

**Why This Change:**

The `_create_encoders()` function sets up audio encoding for recording:
- Matroska needs special encoders (MP3, AAC, etc.)
- WAV format doesn't need encoding (stores raw PCM)
- Pipe format also doesn't need encoding (streams raw PCM)

By adding `MS_FILE_FORMAT_PIPE` to the fall-through case, pipe recording gets the same treatment as WAV (no encoding), because:
- Forwarder process handles encoding (if needed)
- Linphone just streams raw PCM to the pipe

**Impact:**

Pipe format correctly bypasses unnecessary encoding steps, reducing CPU usage.

---

#### Change 8c: Source Creation for Pipe Format

**Before:**
```c
static void _create_sources(MSMediaRecorder *obj) {
    switch(obj->file_format) {
        case MS_FILE_FORMAT_MATROSKA:
            // ... matroska source setup
            break;
        case MS_FILE_FORMAT_UNKNOWN:
            break;
    }
}
```

**After:**
```c
static void _create_sources(MSMediaRecorder *obj) {
    switch(obj->file_format) {
        case MS_FILE_FORMAT_MATROSKA:
            // ... matroska source setup
            break;
        case MS_FILE_FORMAT_PIPE:
        case MS_FILE_FORMAT_UNKNOWN:
            break;
    }
}
```

**Why This Change:**

The `_create_sources()` function sets up audio source creation:
- Matroska may need special audio sources
- Pipe uses standard audio sources (same as WAV)

By including pipe in the fall-through case, it gets the default audio source setup, which is correct.

**Impact:**

Audio sources are properly initialized for pipe streaming without special handling.

---

#### Change 8d: Pin Format Configuration for Pipe

**Before:**
```c
static void _set_pin_fmt(MSMediaRecorder *obj) {
    switch(obj->file_format) {
        case MS_FILE_FORMAT_MATROSKA:
            // ... matroska pin format setup
            break;
        case MS_FILE_FORMAT_UNKNOWN:
            break;
    }
}
```

**After:**
```c
static void _set_pin_fmt(MSMediaRecorder *obj) {
    switch(obj->file_format) {
        case MS_FILE_FORMAT_MATROSKA:
            // ... matroska pin format setup
            break;
        case MS_FILE_FORMAT_PIPE:
            ms_filter_call_method(obj->audio_source, MS_FILTER_GET_SAMPLE_RATE, &sample_rate);
            ms_filter_call_method(obj->audio_source, MS_FILTER_GET_NCHANNELS, &nchannels);
            ms_filter_call_method(obj->recorder, MS_FILTER_SET_SAMPLE_RATE, &sample_rate);
            ms_filter_call_method(obj->recorder, MS_FILTER_SET_NCHANNELS, &nchannels);
            obj->audio_pin_fmt.pin = 0;
            obj->audio_pin_fmt.fmt = ms_factory_get_audio_format(obj->factory, "pcm", sample_rate, nchannels, NULL);
            break;
        case MS_FILE_FORMAT_UNKNOWN:
            break;
    }
}
```

**Why This Change:**

Pin format configuration ensures audio filters are connected with compatible parameters:
1. Get sample rate from audio source (e.g., 16000 Hz)
2. Get number of channels from audio source (e.g., 1 for mono)
3. Configure the pipe sink filter with the same parameters
4. Set audio format to "pcm" (raw PCM, not encoded)

This is **critical** because:
- The audio source outputs at sample_rate X with Y channels
- The pipe sink input must accept the same format
- If formats don't match, audio won't flow correctly

**How It Works:**

```c
// Audio source: 16000 Hz, 1 channel
// Pipe sink needs to be configured to accept 16000 Hz, 1 channel
ms_filter_call_method(obj->recorder, MS_FILTER_SET_SAMPLE_RATE, &16000);
ms_filter_call_method(obj->recorder, MS_FILTER_SET_NCHANNELS, &1);

// Now audio can flow: Source → Pipe Sink
//                     16000Hz, 1ch → 16000Hz, 1ch ✓
```

**Impact:**

Without this configuration, audio would not flow to the pipe, or would flow at incorrect format, causing:
- No audio in the pipe
- Forwarder receiving corrupted/undecodable data
- Streaming failure

This change ensures clean audio flow from source to pipe sink.

---

## New Files

### File: `include/mediastreamer2/mspipesink.h`

**Location:** `/mediastreamer2/include/mediastreamer2/mspipesink.h` (NEW)

**Purpose:** Public header file for the pipe sink filter

**Contents:**

```c
#ifndef MS_PIPE_SINK_H
#define MS_PIPE_SINK_H

#include <mediastreamer2/msfilter.h>

#ifdef __cplusplus
extern "C" {
#endif

/* define methods for MSPipeSink filter */
#define MS_PIPE_SINK_OPEN		MS_FILTER_METHOD(MS_PIPE_SINK_ID,0,const char)
#define MS_PIPE_SINK_START		MS_FILTER_METHOD_NO_ARG(MS_PIPE_SINK_ID,1)
#define MS_PIPE_SINK_STOP		MS_FILTER_METHOD_NO_ARG(MS_PIPE_SINK_ID,2)
#define MS_PIPE_SINK_CLOSE		MS_FILTER_METHOD_NO_ARG(MS_PIPE_SINK_ID,3)

extern MSFilterDesc ms_pipe_sink_desc;

#ifdef __cplusplus
}
#endif

#endif /* MS_PIPE_SINK_H */
```

**What It Defines:**

1. **MS_PIPE_SINK_OPEN**: Method to open a named pipe
   - Takes a path string as argument
   - Example: `ms_filter_call_method(filter, MS_PIPE_SINK_OPEN, "/tmp/call.pipe")`

2. **MS_PIPE_SINK_START**: Start writing to pipe
   - No arguments
   - Example: `ms_filter_call_method_noarg(filter, MS_PIPE_SINK_START)`

3. **MS_PIPE_SINK_STOP**: Stop writing (pause)
   - No arguments

4. **MS_PIPE_SINK_CLOSE**: Close the pipe
   - No arguments

5. **ms_pipe_sink_desc**: Filter descriptor (implementation details in .c file)

**Why This File:**

This header is the public interface. When application code (or mediastreamer2 itself) needs to interact with the pipe sink filter, it includes this header and calls the methods defined here.

**Import Graph:**

```
audioconference.c ─┐
audiostream.c      ├→ mspipesink.h ─→ mspipesink.c (implementation)
msmediarecorder.c ─┘
```

---

### File: `src/audiofilters/mspipesink.c`

**Location:** `/mediastreamer2/src/audiofilters/mspipesink.c` (NEW)

**Size:** ~400 lines

**Purpose:** Complete implementation of the named pipe audio sink filter

**Architecture Overview:**

```c
┌─────────────────────────────────────────────────────┐
│         MSPipeSink Filter Implementation             │
├─────────────────────────────────────────────────────┤
│                                                      │
│  State Machine:                                      │
│  ┌──────────┐      ┌──────────┐      ┌────────────┐ │
│  │  Closed  │──→  │  Paused  │──→  │   Running  │ │
│  └──────────┘      └──────────┘      └────────────┘ │
│       ▲                ▲                     │        │
│       │                └─────────────────────┘        │
│       └────────────────────────────────────────┘     │
│                                                      │
│  Main Operations:                                    │
│  • open(path)    - Open named pipe at path          │
│  • start()       - Transition from Paused→Running   │
│  • stop()        - Transition from Running→Paused   │
│  • close()       - Transition to Closed             │
│                                                      │
│  Process Loop:                                       │
│  • Read incoming audio packets from input queue     │
│  • Write raw bytes to named pipe (non-blocking)     │
│  • Handle errors (EAGAIN=full, EPIPE=disconnected) │
│  • Track statistics (bytes written, errors, etc.)   │
│                                                      │
└─────────────────────────────────────────────────────┘
```

---

#### Data Structure: PipeSinkStateData

```c
typedef struct PipeSinkStateData {
    int fd;                          // File descriptor for pipe
    int rate;                        // Audio sample rate (8000, 16000, etc.)
    int nchannels;                   // Number of channels (1=mono, 2=stereo)
    PipeSinkState state;             // Current state (Closed, Paused, Running)
    char *mime;                      // MIME type (e.g., "pcm", "L16")
    bool_t swap;                     // Need byte-swapping? (for L16 codec)
    char *pipe_path;                 // Full path to named pipe

    // DEBUG: Performance tracking
    uint64_t total_bytes_written;    // Total bytes written since open
    uint64_t total_write_calls;      // Total write() calls
    uint64_t total_packets_discarded;// Packets dropped (pipe full, etc.)
    uint64_t total_partial_writes;   // Partial writes (less than requested)
    uint64_t total_pipe_full_drops;  // Drops due to EAGAIN (pipe buffer full)
} PipeSinkStateData;
```

**Why This Structure:**

- **fd**: System file descriptor for the open pipe
- **rate/nchannels**: Audio format info for format negotiation
- **state**: Tracks whether filter is closed, paused, or actively writing
- **mime/swap**: Handle different audio codecs (L16 requires byte swapping on some platforms)
- **Statistics**: DEBUG counters for monitoring and troubleshooting streaming health

---

#### Key Functions:

**1. pipe_sink_init(MSFilter *f)**

```c
static void pipe_sink_init(MSFilter *f) {
    PipeSinkStateData *s = ms_new0(PipeSinkStateData, 1);
    s->rate = 8000;              // Default: 8kHz
    s->nchannels = 1;            // Default: mono
    s->state = PipeSinkClosed;
    s->mime = "pcm";
    s->fd = -1;                  // No pipe open yet
    f->data = s;
}
```

**Purpose:** Initialize the filter state when created

**When Called:** By mediastreamer2 when `ms_factory_create_filter(factory, MS_PIPE_SINK_ID)` is called

---

**2. pipe_sink_open(MSFilter *f, void *arg)**

```c
static int pipe_sink_open(MSFilter *f, void *arg) {
    PipeSinkStateData *s = (PipeSinkStateData *)f->data;
    const char *pipe_path = (const char *)arg;

    // Close any existing pipe
    if (s->fd >= 0) {
        pipe_sink_close(f, NULL);
    }

    // Open the named pipe with non-blocking I/O
    s->fd = open(pipe_path, O_RDWR | O_NONBLOCK);

    if (s->fd < 0) {
        ms_error("Could not open pipe %s — errno=%d: %s", 
                 pipe_path, errno, strerror(errno));
        return -1;
    }

    s->pipe_path = ms_strdup(pipe_path);
    s->state = PipeSinkPaused;  // Opened but not yet writing
    return 0;
}
```

**What It Does:**

1. Close any previously open pipe
2. Open the named pipe with `O_NONBLOCK` flag (non-blocking mode)
3. Store the file descriptor and path
4. Set state to Paused (ready but not writing)
5. Handle errors gracefully (ENXIO, ENOENT, EACCES)

**Why O_RDWR | O_NONBLOCK?**

- `O_RDWR`: Open for reading and writing (in case forwarder hasn't started yet)
- `O_NONBLOCK`: Don't block if pipe buffer is full
  - If we blocked, audio processing would hang
  - With non-blocking, we drop packets and continue (acceptable for streaming)

**When Called:** When application calls `audio_stream_record(stream, "/tmp/call.pipe")`

---

**3. pipe_sink_start(MSFilter *f, void *arg)**

```c
static int pipe_sink_start(MSFilter *f, void *arg) {
    PipeSinkStateData *s = (PipeSinkStateData *)f->data;

    if (s->state != PipeSinkPaused) {
        ms_error("Cannot start — state=%d (expected PipeSinkPaused)", s->state);
        return -1;
    }

    if (s->fd < 0) {
        ms_error("Pipe was not opened successfully");
        return -1;
    }

    ms_mutex_lock(&f->lock);
    s->state = PipeSinkRunning;
    ms_mutex_unlock(&f->lock);

    ms_message("MSPipeSink: now RUNNING — audio will be written to fd=%d", s->fd);
    return 0;
}
```

**What It Does:**

1. Verify pipe is opened (fd >= 0)
2. Verify state is Paused (can't start if already running)
3. Change state to Running
4. Now `pipe_sink_process()` will write audio to pipe

**Why This Two-Step (open then start)?**

MediaStreamer2 initialization sequence:
1. Create filters
2. Connect filters (set input/output formats)
3. **Start** all filters when ready

This allows time to:
- Open the pipe
- Negotiate audio format (sample rate, channels)
- Start forwarder process
- **Then** start writing audio

**When Called:** By mediastreamer2 after configuration is complete

---

**4. pipe_sink_process(MSFilter *f)**

This is the **core function** called by mediastreamer2 every ~10ms with incoming audio data.

```c
static void pipe_sink_process(MSFilter *f) {
    PipeSinkStateData *s = (PipeSinkStateData *)f->data;
    mblk_t *m;

    ms_mutex_lock(&f->lock);
    
    while ((m = ms_queue_get(f->inputs[0])) != NULL) {
        int len = (int)(m->b_wptr - m->b_rptr);  // Audio data size

        // Check if we can write
        if (s->state != PipeSinkRunning || s->fd < 0) {
            s->total_packets_discarded++;
            freemsg(m);
            continue;
        }

        // Handle byte swapping for L16 codec if needed
        if (s->swap) {
            // Swap every 2 bytes (for little-endian to big-endian conversion)
            for (int i = 0; i < len; i += 2) {
                unsigned char tmp = bytes[i];
                bytes[i] = bytes[i + 1];
                bytes[i + 1] = tmp;
            }
        }

        // Write to pipe (non-blocking)
        ssize_t written_bytes = write(s->fd, m->b_rptr, len);

        if (written_bytes == -1) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                // Pipe buffer is full — drop this packet
                s->total_pipe_full_drops++;
                ms_warning("Pipe full — dropping %d bytes", len);
            } else if (errno == EPIPE) {
                // Forwarder disconnected
                close(s->fd);
                s->fd = -1;
                s->state = PipeSinkPaused;
                ms_warning("Forwarder disconnected — pausing");
            } else {
                // Other error (permission, I/O error, etc.)
                ms_error("Write error: %s", strerror(errno));
            }
        } else if (written_bytes < len) {
            // Partial write (rare, but possible on slow pipes)
            s->total_partial_writes++;
            s->total_bytes_written += written_bytes;
        } else {
            // Full write successful
            s->total_bytes_written += written_bytes;
        }

        freemsg(m);
    }

    ms_mutex_unlock(&f->lock);
}
```

**What It Does:**

1. **Get audio packets** from mediastreamer2 input queue
2. **Check state** - only write if Running
3. **Byte swap** if needed for L16 codec
4. **Write to pipe** using `write()` (non-blocking)
5. **Handle errors**:
   - EAGAIN: Pipe full → Drop packet → Continue
   - EPIPE: Reader disconnected → Pause filter
   - Other: Log error
6. **Track statistics** for debugging
7. **Free message** after processing

**Error Handling Philosophy:**

This is **streaming**, not **file recording**:
- File recording: Every byte matters → Error if any drop
- Streaming: Real-time → Dropping packets is acceptable
  - Forwarder can't keep up? Drop audio
  - Forwarder disconnected? Pause gracefully
  - Important: Don't crash the call or Linphone

**When Called:** Every ~10ms with new audio data

---

**5. pipe_sink_stop(MSFilter *f, void *arg)**

```c
static int pipe_sink_stop(MSFilter *f, void *arg) {
    PipeSinkStateData *s = (PipeSinkStateData *)f->data;

    ms_mutex_lock(&f->lock);
    s->state = PipeSinkPaused;
    ms_mutex_unlock(&f->lock);

    ms_message("MSPipeSink: PAUSED — pipe still open, no audio written");
    return 0;
}
```

**What It Does:**

- Change state from Running → Paused
- Pipe remains open
- Audio is not written (process function skips it)

**Use Case:**

When user clicks "Pause Recording" but wants to resume later without re-opening the pipe.

---

**6. pipe_sink_close(MSFilter *f, void *arg)**

```c
static int pipe_sink_close(MSFilter *f, void *arg) {
    PipeSinkStateData *s = (PipeSinkStateData *)f->data;
    ms_mutex_lock(&f->lock);
    
    // Close file descriptor
    if (s->fd >= 0) {
        close(s->fd);
        s->fd = -1;
    }
    
    // Free pipe path string
    if (s->pipe_path) {
        ms_free(s->pipe_path);
        s->pipe_path = NULL;
    }
    
    s->state = PipeSinkClosed;
    ms_mutex_unlock(&f->lock);
    
    return 0;
}
```

**What It Does:**

- Close the named pipe (fd)
- Free allocated memory
- Set state to Closed
- Pipe can be re-opened if needed

**When Called:** When call ends or recording is disabled

---

#### Filter Descriptor

```c
MSFilterDesc ms_pipe_sink_desc = {
    .id       = MS_PIPE_SINK_ID,
    .name     = "MSPipeSink",
    .text     = N_("Named pipe audio sink"),
    .category = MS_FILTER_OTHER,
    .ninputs  = 1,              // One audio input
    .noutputs = 0,              // No audio output (write-only)
    .init     = pipe_sink_init,
    .process  = pipe_sink_process,
    .uninit   = pipe_sink_uninit,
    .methods  = pipe_sink_methods  // OPEN, START, STOP, CLOSE, etc.
};
```

**What It Registers:**

This descriptor tells mediastreamer2:
- Filter ID: MS_PIPE_SINK_ID
- Name: "MSPipeSink"
- Has 1 input (audio in), 0 outputs (audio doesn't flow out)
- Functions to call: init, process, uninit
- Methods: open, start, stop, close, set sample rate, set channels, etc.

**Why Needed:**

When code does:
```c
MSFilter *filter = ms_factory_create_filter(factory, MS_PIPE_SINK_ID);
```

The factory looks up MS_PIPE_SINK_ID in its registry, finds `ms_pipe_sink_desc`, and instantiates the filter using the functions defined there.

---

## Integration Flow

### Single Call Recording to Pipe

```
Application Code:
├─ Enable recording: audio_stream_record(stream, "/tmp/call.pipe")
│  ├─ audiostream.c: setup_recorder() detects .pipe extension
│  ├─ Creates MSPipeSink filter (MS_PIPE_SINK_ID)
│  ├─ Configures sample rate, channels via _set_pin_fmt()
│  └─ State: Ready to write
│
├─ pipe_sink_open() called with "/tmp/call.pipe"
│  ├─ open() named pipe with O_NONBLOCK
│  ├─ State: Paused (opened but not writing)
│  └─ Waits for forwarder process to be ready
│
├─ Forwarder process starts reading from pipe
│  └─ State: Ready
│
├─ pipe_sink_start() called
│  └─ State: Running (now writing to pipe)
│
├─ Audio Processing Loop (every ~10ms):
│  ├─ Audio captured from microphone
│  ├─ Audio received from network
│  ├─ Passed to pipe sink filter
│  ├─ pipe_sink_process() writes to pipe
│  └─ Forwarder reads and streams via UDP
│
└─ Call ends or recording disabled:
   ├─ pipe_sink_stop() → State: Paused
   ├─ pipe_sink_close() → State: Closed, fd closed
   ├─ Forwarder process detects EOF or EPIPE
   └─ Streaming ends gracefully
```

### Conference Call Recording to Pipe

```
Application Code:
├─ Create conference endpoint: ms_audio_endpoint_new_recorder(factory, "/tmp/conf.pipe")
│  ├─ audioconference.c detects .pipe extension
│  ├─ Creates MSPipeSink filter
│  └─ Mixes audio from all participants
│
├─ Same flow as single call
│  ├─ open → Paused
│  ├─ start → Running
│  ├─ process → Write to pipe
│  └─ close → Closed
│
└─ Result: Conference audio streamed to pipe in real-time
```

---

## Deep Dive: Why Pipe Sink?

### The Problem

**Traditional File Recording (before pipes):**

```
Linphone Core
├─ Capture microphone audio (16-bit PCM, 16kHz)
├─ Decode network audio (16-bit PCM, 16kHz)
├─ Mix audio streams
└─ Write to WAV file
   ├─ WAV header (44 bytes)
   └─ Audio data: 16 bits × 16,000 samples/sec × channels × duration
      
For 8-hour call (mono):
= 16 bits × 16,000 × 1 × (8 × 3600 seconds)
= 2 bytes × 16,000 × 28,800
= ~921,600,000 bytes
= ~921 MB per call

Conference call with 5 participants for 8 hours:
= 921 MB × 5 = 4.6 GB (just for one conference!)
```

**Storage Impact on Embedded Device (AM5728):**
- Typical embedded storage: 16GB eMMC
- Multiple concurrent calls: 5-10 concurrent conferences
- Result: **Storage fills in hours**, device stops accepting calls

**Solution Needed:**
- Don't write large files to device
- Stream audio to remote service in real-time
- Device storage stays clean
- Recordings available on remote server

---

### Why Named Pipes (FIFO)?

**Option 1: Socket Streaming**
```
Linphone → UDP/TCP → Forwarder Network Socket
Pros: Works over network
Cons: Complex protocol, buffering issues, reliability concerns
```

**Option 2: File Streaming (write + read simultaneously)**
```
Linphone writes to file → Forwarder reads from file → Deletes file when done
Pros: Simple
Cons: Still uses storage, file locking issues, disk I/O bottleneck
```

**Option 3: Named Pipe (FIFO) ← CHOSEN**
```
Linphone writes to pipe → Forwarder reads from pipe
Pros:
  ✓ Zero disk storage used
  ✓ Kernel-buffered (efficient)
  ✓ Simple producer-consumer pattern
  ✓ In-memory buffer (~64KB on Linux)
  ✓ Automatic backpressure handling (EAGAIN)
  ✓ Works between processes on same machine
  ✓ Handles disconnection gracefully (EPIPE)
```

---

### How Pipes Work (Technical Details)

**Creation:**
```bash
mkfifo /tmp/call.pipe
ls -la /tmp/call.pipe
# prw-rw-rw- 1 root root 0 Jan 15 10:30 /tmp/call.pipe
# 'p' prefix indicates it's a pipe (FIFO), not a regular file
```

**Writing (Linphone):**
```c
int fd = open("/tmp/call.pipe", O_WRONLY | O_NONBLOCK);
write(fd, audio_data, 2048);  // Non-blocking write
```

**Reading (Forwarder):**
```c
int fd = open("/tmp/call.pipe", O_RDONLY);
read(fd, buffer, 2048);  // Blocks until data available
```

**Kernel Buffering:**
```
┌─────────────┐     ┌──────────────────┐     ┌──────────────┐
│   Linphone  │────▶│  Kernel FIFO     │────▶│  Forwarder   │
│   (writer)  │     │  Buffer (64KB)   │     │  (reader)    │
└─────────────┘     └──────────────────┘     └──────────────┘

Linphone writes:  1920 bytes every 10ms
Forwarder reads:  19200 bytes every 100ms

Kernel buffer absorbs timing differences:
- If Forwarder slow: Buffer fills up
- Buffer reaches limit: write() returns EAGAIN
- Linphone drops packets: Acceptable for streaming
- Forwarder catches up: Normal operation resumes
```

---

### Error Handling Philosophy

**EAGAIN (Pipe Full):**
```c
// Forwarder process is slow, can't keep up reading
// Pipe buffer is completely full
if (errno == EAGAIN) {
    // Option A: Block (NO - would hang audio)
    // Option B: Drop packet (YES - acceptable for streaming)
    s->total_packets_discarded++;
}
```

Why acceptable?
- Streaming is inherently lossy (UDP is also lossy)
- Short packet drops (20ms) are imperceptible in audio
- Better to drop packet than hang audio processing
- Forwarder catches up, normal operation resumes

**EPIPE (Broken Pipe - Reader Disconnected):**
```c
// Forwarder process crashed or was killed
// No reader on the other end of the pipe
if (errno == EPIPE) {
    close(s->fd);
    s->state = PipeSinkPaused;  // Graceful pause
    // Call continues without streaming
}
```

Why graceful?
- User is on the call
- Call should NOT drop because forwarder crashed
- Just pause streaming, user can restart forwarder
- When user reconnects forwarder, streaming resumes

---

### Advantages Over WAV Files

| Aspect | WAV Files | Named Pipes |
|--------|-----------|------------|
| **Storage** | 921 MB per 8-hour call | 0 MB (streamed) |
| **Duration** | Limited by disk space | Unlimited |
| **Streaming** | Copy file after call | Real-time |
| **Backpressure** | None (writes always succeed) | EAGAIN when buffer full |
| **Disconnection** | File corrupted | Graceful error handling |
| **Multiple calls** | Multiple files on disk | Multiple pipes in /tmp |
| **Availability** | Available after call ends | Available immediately (streaming) |

---

### Typical Deployment

```
┌────────────────────────────────────────────────────────┐
│              Embedded Device (AM5728)                   │
│  ┌──────────────────────────────────────────────────┐  │
│  │ Linphone SIP Stack (mediastreamer2 with pipes)    │  │
│  │                                                   │  │
│  │ Call A: /tmp/call_A.pipe ──┐                     │  │
│  │ Call B: /tmp/call_B.pipe ──┤                     │  │
│  │ Conference: /tmp/conf.pipe ─┼─→ [Multiple        │  │
│  │                            │   Forwarders]       │  │
│  │                            └─→ [Each reads      │  │
│  │                                 from its pipe]   │  │
│  └──────────────────────────────────────────────────┘  │
│                          │                               │
│  ┌──────────────────────┴──────────────────────────┐  │
│  │ Forwarder Processes (UDP Streaming)             │  │
│  │ - Read from /tmp/call_A.pipe                    │  │
│  │ - Stream to 192.168.1.100:5000 (UDP)            │  │
│  │ - Encode to MP3/Opus if needed                  │  │
│  │ - Handle errors gracefully                      │  │
│  └──────────────────────────────────────────────────┘  │
│                          │                               │
└──────────────────────────┼───────────────────────────────┘
                          │
                    ┌─────▼──────┐
                    │ Cloud/On-Premise
                    │ Recording Service
                    │
                    ├─ Storage: Unlimited
                    ├─ Processing: AI/ML
                    ├─ Backup: Automated
                    └─ Retention: Policy-based
```

**Benefits:**
- Device storage never fills
- Recordings available immediately (not after call ends)
- Central processing and storage
- Scalable (add more forwarders if needed)
- Resilient (call continues even if streaming fails)

---

## Testing & Verification

### Unit Tests (Linphone SDK Level)

```bash
# Test 1: Pipe creation and basic write
gcc -o test_pipe test_pipe.c -L/usr/local/lib -lmediastreamer_voip -lortp
./test_pipe

# Test 2: Single call recording to pipe
./test_call_record_pipe --duration 30 --output /tmp/test.pipe

# Test 3: Conference recording to pipe
./test_conference_record_pipe --participants 3 --duration 60 --output /tmp/test.pipe

# Test 4: Error handling
./test_pipe_errors --scenario disconnect  # Forwarder disconnects
./test_pipe_errors --scenario full        # Pipe buffer full (EAGAIN)
```

### Integration Tests (Application Level)

After SDK changes are integrated into application:

```bash
# Test 1: Verify pipe sink is available
# Application should list available recorders
app --list-recorders | grep -i pipe
# Output: MS_PIPE_SINK_ID available

# Test 2: Record single call to pipe
app --enable-sip --sip-user user1
app --call user2
app --record-to /tmp/call.pipe
# Verify: /tmp/call.pipe exists and has data

# Test 3: Record conference to pipe
app --enable-sip --sip-user user1
app --call user2 --conference
app --call user3 --conference
app --record-conf-to /tmp/conf.pipe
# Verify: /tmp/conf.pipe exists and has mixed audio

# Test 4: Forwarder integration
./forwarder --input /tmp/call.pipe --output udp://192.168.1.100:5000 &
# Verify: Audio received on remote service
```

### Debugging Checklist

- [ ] Pipe file exists: `ls -la /tmp/*.pipe`
- [ ] Pipe has data: `du /tmp/*.pipe` (file size growing)
- [ ] Forwarder connected: Check logs for "Pipe opened" message
- [ ] Audio flowing: `DEBUG=1 strace -e write` to see write calls
- [ ] No EAGAIN drops: Check statistics for pipe_full_drops count
- [ ] Proper cleanup: Pipe removed after call ends

---

## Summary of Changes

| Component | Files Changed | Lines Changed | Purpose |
|-----------|---------------|---------------|---------|
| **bctoolbox** | 1 | 3 lines | CMake build fixes for MbedTLS detection |
| **mediastreamer2** | 8 modified | ~50 lines total | Pipe format support in recording system |
| **mediastreamer2** | 2 new files | ~500 lines | Pipe sink filter implementation |
| **Total** | 11 files | ~550 lines | Named pipe streaming for call recording |

---

## Related Documentation

For integration with your application, see:
- `README.md` - Build and deployment guide
- `APPLICATION_CHANGES.md` - How to use pipe recording in your application

---

## Support & Troubleshooting

### Common Issues

**Issue 1: "Cannot open pipe - ENXIO"**
```
Error: MSPipeSink [OPEN FAILED]: could not open pipe /tmp/call.pipe — errno=6: No such device or address
Reason: Forwarder process not running or pipe not created
Solution: Start forwarder process before enabling recording
```

**Issue 2: "Pipe full - dropping packets"**
```
Warning: MSPipeSink [PIPE FULL]: EAGAIN — discarding packets
Reason: Forwarder process slow, can't keep up reading
Solution: Optimize forwarder performance or upgrade hardware
```

**Issue 3: "EPIPE - Forwarder disconnected"**
```
Warning: MSPipeSink [EPIPE]: Forwarder disconnected
Reason: Forwarder crashed or was killed
Solution: Restart forwarder process (call continues without streaming)
```

All changes are backwards compatible and do not affect existing file recording functionality.
