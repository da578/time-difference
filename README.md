# Time Difference Calculator

A modular, strict C17 library and CLI tool for calculating and formatting elapsed time durations across 24-hour cycles.

## Features

- **Strict Type Safety** \
Uses `time_hms_t` structure rather than untyped raw arrays.
- **Midnight Rollover Handling** \
Accurately computes duration when end time falls on the next calendar day.
- **Buffer Overflow Safe** \
Robust input validation and buffer length checks.

## Build and Run

```powershell
# Configure & Build
cmake -B build
cmake --build build

# Run Executable
.\build\time_difference.exe
```

## Documentation Generation

```powershell
# Build Doxygen docs
cmake --build build --target docs

# Open HTML documentation
start build\docs\html\index.html
```
```
