s# 🎵 DSP in C

**DSP-in-C** is a collection of **Digital Signal Processing (DSP)** algorithms implemented from scratch in pure **C**.  
The goal of this project is to provide lightweight, educational, and efficient implementations of core DSP concepts, suitable for both **learning** and **embedded system applications**.

---

## ✨ Features

- 📉 **Filters**
  - FIR (Finite Impulse Response)
  - Moving Average
  - (IIR planned)

- ⚡ **Transforms**
  - Discrete Fourier Transform (DFT)
  - Fast Fourier Transform (FFT) *(coming soon)*

- 🎚️ **Signal Operations**
  - Convolution
  - Correlation
  - Resampling *(planned)*

- 🎵 **Audio / Signal Processing**
  - Basic waveform generators (sine, square, noise – *planned*)
  - Real-time audio demos *(future roadmap)*

---

## Example code 
#include <stdio.h>

#define N 5 // filter length

// FIR filter implementation
void fir_filter(float* input, float* output, int length, float* coeffs) {
    for (int n = 0; n < length; n++) {
        output[n] = 0;
        for (int k = 0; k < N; k++) {
            if (n - k >= 0) {
                output[n] += coeffs[k] * input[n - k];
            }
        }
    }
}

int main() {
    float input[10]  = {1,2,3,4,5,0,0,0,0,0};
    float output[10];
    float coeffs[N]  = {0.2,0.2,0.2,0.2,0.2}; // moving average

  fir_filter(input, output, 10, coeffs);

  for (int i = 0; i < 10; i++) {
        printf("%f\n", output[i]);
    }
    return 0;
}
#License
📜 License

This project is licensed under the MIT License – free to use, modify, and distribute.


