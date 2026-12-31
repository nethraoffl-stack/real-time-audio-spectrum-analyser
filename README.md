# 🎧 Real-Time Audio Spectrum Analyser

An ESP32-based audio spectrum analyser that captures sound through a digital microphone, processes it using FFT, and displays real-time frequency activity on an OLED screen.

This is my first independent ECE project, where I explored microcontrollers, digital audio processing, and hardware interfacing.

## ✨ Features

- Real-time audio input using the INMP441 microphone.
- Audio processing using Fast Fourier Transform (FFT).
- 18 frequency bands displayed as dynamic bars.
- Animated bar movement with smoothing.
- Peak indicators to show frequency activity.
- OLED visualisation using an SH1106 display.

## 🛠️ Components Used

| Component | Purpose |
|---|---|
| ESP32 Development Board | Main microcontroller |
| INMP441 Microphone | Digital audio input |
| 1.3-inch SH1106 OLED | Visual output |
| Jumper Wires | Connections |

## ⚙️ How It Works

1. The INMP441 microphone captures audio.
2. The ESP32 reads the digital audio samples through its I2S interface.
3. The samples are processed using FFT.
4. The resulting frequency magnitudes are grouped into 18 frequency bands.
5. The OLED displays the frequency activity as animated bars.

## 💻 Software and Libraries

- Arduino IDE
- Adafruit GFX Library
- Adafruit SH110X Library
- ESP_I2S
- arduinoFFT

## 📁 Repository Structure

```text
real-time-audio-spectrum-analyser/
│
├── src/
│   └── main.ino
│
├── docs/
│   └── project-documentation.md
│
├── images/
│   └── .gitkeep
│
├── LICENSE
└── README.md
```

## 🔌 Hardware Connections

See [Hardware Connections](docs/project-documentation.md) for the wiring details.

## 🚧 Challenges and Limitations

- Understanding I2S communication between the ESP32 and microphone.
- Getting the OLED display working with the SH1106 driver.
