# Hardware Connections

This section documents the wiring between the ESP32, INMP441 microphone, and SH1106 OLED display.

## 1. INMP441 Microphone

The INMP441 is a digital microphone that communicates with the ESP32 through the I2S interface.

| INMP441 Pin | ESP32 Pin |
|---|---|
| VDD | 3.3V |
| GND | GND |
| SCK | GPIO 26 |
| WS | GPIO 25 |
| SD | GPIO 33 |
| L/R | GND |

## 2. SH1106 OLED Display

The OLED display communicates with the ESP32 through the I2C interface.

| OLED Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

## 3. Communication Interfaces

- **I2S:** Used to receive digital audio data from the INMP441 microphone.
- **I2C:** Used to communicate with the SH1106 OLED display.
---

# Working Principle

The Real-Time Audio Spectrum Analyser works by capturing sound, converting it into digital samples, analysing its frequency components, and displaying the results on an OLED screen.

## 1. Audio Input

The INMP441 microphone captures surrounding sound and converts it into digital audio data.

The ESP32 receives this data through its I2S interface.

## 2. Audio Sampling

The ESP32 collects 1,024 audio samples at a sampling frequency of 16,000 Hz.

These samples form the input for frequency analysis.

## 3. Signal Processing

Before analysis, the average value of the samples is calculated and removed to eliminate the DC offset.

A Hamming window is then applied to reduce spectral leakage, which can otherwise affect the frequency analysis.

## 4. Fast Fourier Transform (FFT)

The FFT converts the audio signal from the time domain into the frequency domain.

This allows the system to identify the different frequency components present in the captured sound.

## 5. Frequency Band Division

The frequency spectrum is divided into 18 bands.

The magnitude of each band is calculated and normalised relative to the strongest band.

A noise gate is also used to suppress low-level background readings.

## 6. OLED Visualisation

The calculated magnitudes are converted into bar heights and displayed on the SH1106 OLED.

Smoothing is applied to make the bars move more naturally, while peak indicators briefly hold higher values before falling.

The result is a real-time, 18-band audio spectrum visualisation.
---

# Technical Specifications

| Parameter | Value |
|---|---|
| Microcontroller | ESP32 |
| Microphone | INMP441 |
| Display | 1.3-inch SH1106 OLED |
| Audio Interface | I2S |
| Display Interface | I2C |
| Sampling Frequency | 16,000 Hz |
| Number of Samples | 1,024 |
| FFT Algorithm | Fast Fourier Transform |
| Frequency Bands | 18 |
| Noise Gate | 18,000 |
| OLED Resolution | 128 × 64 pixels |

## Display Processing

The visualisation uses three techniques to improve its appearance:

- **Normalisation:** Scales the frequency magnitudes relative to the strongest band.
- **Smoothing:** Reduces sudden changes in bar height.
- **Peak Hold:** Temporarily displays peak indicators before they gradually decrease.

*Note: The displayed bars represent relative frequency magnitudes, not calibrated sound pressure levels.*
---

# Testing and Challenges

## Testing

The project was tested in stages:

| Test | Observation |
|---|---|
| OLED initialisation | Display successfully initialised. |
| Microphone initialisation | ESP32 successfully received audio through I2S. |
| Initial frequency visualisation | Bass, Mid, and Treble bars were displayed. |
| 18-band implementation | Expanded the visualisation to 18 frequency bands. |
| Audio playback | Bars responded dynamically while music was played. |

## Challenges Faced

### 1. OLED Display Setup

Getting the OLED display working involved identifying the correct display driver and setting up the connections.

### 2. I2S Communication

Understanding how the ESP32 communicates with the INMP441 microphone was an important part of the project.

### 3. FFT Implementation

Processing the audio samples and dividing the frequency spectrum into 18 bands required experimenting with the FFT implementation.

### 4. Bass Response

During quiet-room testing, the bass-frequency bars sometimes showed unusually high readings. This remains an area for further investigation.

## Current Limitations

- Frequency magnitudes are relative, not calibrated sound levels.
- Background noise can influence the visualisation.
- The bass response needs further testing and refinement.
---

# Project Status

<badge color="success">Working prototype</badge>

The 18-band Real-Time Audio Spectrum Analyser has been implemented and tested.

The ESP32 captures audio through the INMP441 microphone, processes the samples using FFT, and displays the resulting frequency activity on the SH1106 OLED.

Further testing and improvements, particularly to the bass-frequency response, are planned.

---

**Project:** Real-Time Audio Spectrum Analyser

**Developed by:** Nethra Karthikeyan

**Year:** 2026
## Future Improvements

- Investigate the unusually high bass readings.
- Test the system using different frequencies and audio sources.
- Refine frequency-band scaling.
- Experiment with additional display effects.
