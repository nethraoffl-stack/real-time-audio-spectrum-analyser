#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <ESP_I2S.h>
#include <arduinoFFT.h>
#include <math.h>

// -----------------------------
// OLED
// -----------------------------

Adafruit_SH1106G display(128, 64, &Wire, -1);

// -----------------------------
// MICROPHONE
// -----------------------------

I2SClass I2S;

#define I2S_BCLK 26
#define I2S_WS 25
#define I2S_DIN 33

// -----------------------------
// FFT
// -----------------------------

const uint16_t SAMPLES = 1024;
const double SAMPLING_FREQUENCY = 16000.0;

int32_t samples[SAMPLES];
double vReal[SAMPLES];
double vImag[SAMPLES];

ArduinoFFT<double> FFT(
vReal,
vImag,
SAMPLES,
SAMPLING_FREQUENCY
);

// -----------------------------
// EQUALISER SETTINGS
// -----------------------------

const int NUM_BARS = 18;

const int BAR_WIDTH = 4;
const int BAR_GAP = 2;
const int BAR_START_X = 10;

const int BAR_BASELINE = 52;
const int MAX_HEIGHT = 39;

const double NOISE_GATE = 18000.0;

// Frequency boundaries for the 18 bands
const uint16_t bandEdges[19] = {
2, 3, 4, 6, 8, 11,
15, 20, 27, 36, 48, 64,
86, 116, 156, 210, 282, 379, 512
};

// Animation variables
float barLevels[NUM_BARS] = {0};
float peakHeights[NUM_BARS] = {0};
int peakHold[NUM_BARS] = {0};

double bandMagnitudes[NUM_BARS];

// -----------------------------
// SETUP
// -----------------------------

void setup() {
Serial.begin(115200);
delay(1000);

```
Wire.begin(21, 22);

// OLED initialisation
if (!display.begin(0x3C, true)) {
    Serial.println("OLED ERROR!");

    while (true) {
        delay(1000);
    }
}

display.clearDisplay();
display.setTextColor(SH110X_WHITE);

display.setTextSize(1);
display.setCursor(27, 24);
display.println("DJ EQUALISER");

display.setCursor(37, 38);
display.println("STARTING...");

display.display();
delay(1500);

// Microphone initialisation
I2S.setPins(I2S_BCLK, I2S_WS, -1, I2S_DIN);

if (!I2S.begin(
        I2S_MODE_STD,
        16000,
        I2S_DATA_BIT_WIDTH_32BIT,
        I2S_SLOT_MODE_MONO,
        I2S_STD_SLOT_LEFT
    )) {

    Serial.println("I2S ERROR!");

    while (true) {
        delay(1000);
    }
}

Serial.println("DJ EQUALISER READY!");
```

}

// -----------------------------
// DRAW DISPLAY
// -----------------------------

void drawDisplay() {
display.clearDisplay();

```
// Header
display.setTextSize(1);
display.setCursor(34, 0);
display.print("DJ EQUALISER");

display.drawFastHLine(
    7, 10, 114, SH110X_WHITE
);

// Draw bars
for (int i = 0; i < NUM_BARS; i++) {

    int x = BAR_START_X + i * (BAR_WIDTH + BAR_GAP);

    int height = constrain(
        (int)round(barLevels[i]),
        0,
        MAX_HEIGHT
    );

    // Main bar
    if (height > 0) {
        display.fillRect(
            x,
            BAR_BASELINE - height,
            BAR_WIDTH,
            height,
            SH110X_WHITE
        );
    }

    // Peak indicator
    int peak = constrain(
        (int)round(peakHeights[i]),
        0,
        MAX_HEIGHT
    );

    if (peak > 0) {
        display.fillRect(
            x,
            BAR_BASELINE - peak - 2,
            BAR_WIDTH,
            2,
            SH110X_WHITE
        );
    }
}

// Baseline
display.drawFastHLine(
    7, BAR_BASELINE, 114, SH110X_WHITE
);

// Frequency labels
display.setCursor(7, 56);
display.print("LOW");

display.setCursor(54, 56);
display.print("MID");

display.setCursor(99, 56);
display.print("HIGH");

display.display();
```

}

// -----------------------------
// MAIN LOOP
// -----------------------------

void loop() {

```
// Read microphone
size_t bytesRead = I2S.readBytes(
    (char*)samples,
    sizeof(samples)
);

if (bytesRead != sizeof(samples)) {
    return;
}

// Calculate mean
double mean = 0;

for (int i = 0; i < SAMPLES; i++) {
    int32_t sample = samples[i] >> 8;

    vReal[i] = (double)sample;
    vImag[i] = 0;

    mean += vReal[i];
}

mean /= SAMPLES;

// Remove DC offset
for (int i = 0; i < SAMPLES; i++) {
    vReal[i] -= mean;
}

// FFT
FFT.windowing(
    FFTWindow::Hamming,
    FFTDirection::Forward
);

FFT.compute(FFTDirection::Forward);
FFT.complexToMagnitude();

// -----------------------------
// CALCULATE 18 FREQUENCY BANDS
// -----------------------------

double globalMaximum = 0;

for (int b = 0; b < NUM_BARS; b++) {

    double magnitude = 0;

    int startBin = bandEdges[b];
    int endBin = bandEdges[b + 1];

    for (int i = startBin; i < endBin; i++) {
        magnitude += vReal[i];
    }

    magnitude /= (endBin - startBin);

    bandMagnitudes[b] = magnitude;

    if (magnitude > globalMaximum) {
        globalMaximum = magnitude;
    }
}

// -----------------------------
// NORMALISE AND ANIMATE BARS
// -----------------------------

for (int b = 0; b < NUM_BARS; b++) {

    float targetHeight = 0;
    double magnitude = bandMagnitudes[b];

    // Suppress background noise
    if (magnitude > NOISE_GATE &&
        globalMaximum > NOISE_GATE) {

        double ratio = magnitude / globalMaximum;

        // Emphasise differences between bands
        targetHeight =
            pow(ratio, 2.0) * MAX_HEIGHT;

        targetHeight = constrain(
            targetHeight, 0, MAX_HEIGHT
        );
    }

    // Smooth movement
    if (targetHeight > barLevels[b]) {

        barLevels[b] =
            barLevels[b] * 0.65 +
            targetHeight * 0.35;

    } else {

        barLevels[b] =
            barLevels[b] * 0.80 +
            targetHeight * 0.20;
    }

    // Peak hold
    if (barLevels[b] >= peakHeights[b]) {

        peakHeights[b] = barLevels[b];
        peakHold[b] = 12;

    } else {

        if (peakHold[b] > 0) {
            peakHold[b]--;

        } else {

            peakHeights[b] -= 0.8;

            if (peakHeights[b] < 0) {
                peakHeights[b] = 0;
            }
        }
    }
}

// Draw display
drawDisplay();
```

}
