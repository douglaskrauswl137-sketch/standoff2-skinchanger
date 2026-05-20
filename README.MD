# Standoff 2 Memory-Based Skin Changer (Windows/Emulator)

A high-performance C++ tool designed for dynamic memory manipulation and signature scanning within memory spaces to achieve real-time asset modifications. 

## Technical Overview
* **Memory Architecture:** Target-independent dynamic offset resolution using pattern matching.
* **Signature Scanning:** Implements custom pattern scanning routines (`EmbeddedSignatures.h`) to find memory targets without relying on hardcoded static offsets, ensuring resilience across minor patch updates.
* **Embedded UI:** Lightweight GUI layer (`EmbeddedUI.h`) built for low overhead and seamless user configuration injection.
* **Deployment Ready:** Integrated with Inno Setup (`UtopiaInstaller.iss`) for standalone desktop distribution.

## Project Structure
* `src/main.cpp` - Entry point, process initialization, and main execution loop.
* `src/SkinChangerBackend.cpp` - Core business logic for process attachment, virtual memory reading/writing, and signature scanning.
* `include/EmbeddedSignatures.h` - Array signature definitions and pattern-matching logic.
* `include/EmbeddedUI.h` - GUI rendering definitions and state management.

## Requirements & Building
* **Compiler:** MSVC with C++17 or C++20 support.
* **IDE:** Visual Studio 2022.
* **Platform:** Windows x64 / x86 targets depending on the target emulator environment.

*Disclaimer: This repository is intended strictly for educational purposes, reverse engineering research, and exploring low-level Windows API memory concepts.*
