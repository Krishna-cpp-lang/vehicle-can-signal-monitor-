# Vehicle CAN Signal Monitor

A C++17 Linux command-line application for reading,
decoding and monitoring automotive CAN signals.

## Project Status

## Project Status

### Completed
- Linux development environment setup using WSL2 + Ubuntu
- Virtual CAN (vcan0) configuration
- CAN send/receive test using cansend and candump
- Git and GitHub project setup
- Initial CMake-based C++ project structure
- CAN frame data model (`CanFrame`)
- Frame source abstraction (`IFrameSource`)
- Log file parsing (`LogFileSource`)
- Parser validation with valid and malformed frames

### In Progress
- JSON-based signal configuration
- Signal decoding

### Pending
- Rule engine
- Alerts and CSV output
- CLI argument handling
- Unit testing
- Live SocketCAN source implementation
- Logging with spdlog
- Coverage / Valgrind / sanitizers

## Development Environment

- Windows 11
- WSL2
- Ubuntu 24.04 LTS
- GCC / G++
- CMake
- Ninja
- VS Code

## Features

- CAN log file input (implemented)
- Live SocketCAN input (implementation pending)
- Signal decoding (in progress)
- Rule-based alerts (pending)
- Automated testing (pending)