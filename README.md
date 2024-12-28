# Adaptive Steganography System

This project implements an advanced data embedding system using **cellular automata**, **wavelet transform**, and the **Least Significant Bit (LSB) technique** for securely embedding images into audio signals. The system is designed with a graphical user interface (GUI) for ease of use and accessibility.

---

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Architecture](#architecture)
- [Installation](#installation)
- [Usage](#usage)
- [Project Structure](#project-structure)
- [Contributing](#contributing)
- [License](#license)

---

## Overview

The **Adaptive Steganography System** enables the secure embedding of image data into audio files by leveraging **cellular automata encryption**, the **Least Significant Bit (LSB) technique**, and **Discrete Wavelet Transform (DWT)**. The methodology ensures minimal perceptual impact on the audio while maintaining robust and secure data embedding.

The system is built on a **Model-View-Controller (MVC)** architecture and includes an intuitive GUI for seamless user interaction.

---

## Features

- **Graphical User Interface (GUI)**: An intuitive interface built with **Qt** for ease of use.
- **Cellular Automata Encryption**: Securely encrypts image data before embedding.
- **Wavelet Transform**: Decomposes audio into multiple frequency bands for selective data embedding.
- **Least Significant Bit (LSB) Technique**: Embeds data at the bit level to minimize perceptual changes in the audio.
- **Multi-Channel Audio Support**: Handles both mono and stereo audio files.
- **Efficient Processing**: Optimized with multi-threading for fast operations.
- **Robust File Handling**: Compatible with various audio formats and integrates with **FFmpeg** for extracting audio from videos.

---

## Architecture

The project follows a **Model-View-Controller (MVC)** architecture:

2. **Model**:

   - Handles core processing, including:
     - Wavelet decomposition and reconstruction.
     - Cellular automata-based encryption.
     - LSB embedding and extraction.
   - Implements reusable modules:
     - **Wavelet Transform Module**: Processes audio signals in the frequency domain.
     - **Cellular Automaton Module**: Encrypts data using cellular automata rules.
     - **LSB Handler Module**: Embeds and retrieves data from audio coefficients.

3. **View**:

   - The GUI is built using **Qt**, enabling users to load files, configure parameters, and visualize results.

4. **Controller**:
   - Serves as the intermediary between the GUI and processing modules, managing the flow of data and operations.

---

## Installation

### Prerequisites

Ensure the following dependencies are installed:

- **C++20** or later
- **FFmpeg**: For audio extraction from videos
- **OpenCV**: For image processing
- **Qt**: For GUI development
- **Wavelib**: For wavelet transform operations
- **CMake**: For building the project

### Steps

4. **Clone the Repository**

   ```bash
   git clone https://github.com/novato-intlignt/AdaptiveSteganographySystem.git
   cd AdaptiveSteganographySystem
   ```

5. **Install Dependencies**
   Ensure that FFmpeg, Eigen, OpenCV, and Qt are installed on your system.

6. **Build the Project**
   ```bash
   mkdir build
   cd build
   cmake ..
   make
   ```

## Usage

### Launching the GUI

To start the GUI, run the following command from the build directory:

```bash
./AdaptiveSteganographySystem
```

## Project Structure

```bash
AdaptiveSteganographySystem/
│
├── CMakeLists.txt          # Build configuration
├── README.md               # Project documentation
├── src/                    # Source code
│   ├── controller/         # Controller classes
│   │   ├── stegoController.cpp
│   │   └── stegoController.h
│   ├── model/              # Core processing modules
│   │   ├── audioProcessor.cpp
│   │   ├── waveletTransform.cpp
│   │   ├── cellularAutomaton.cpp
│   │   ├── LSBHandler.cpp
│   │   ├── audioProcessor.h
│   │   ├── waveletTransform.h
│   │   ├── cellularAutomaton.h
│   │   └── LSBHandler.h
│   ├── utils/              # Utility classes
│   │   ├── fileHandler.cpp
│   │   ├── fileHandler.h
│   └── view/               # GUI implementation
│       ├── mainWindow.cpp
│       └── mainWindow.h
└── assets/                 # Icons and resources
```
