#include <stdio.h>
#include <math.h>
#include <complex.h>
#include <stdlib.h>

#define PI 3.14159265358979323846

// Function to compute the Discrete Fourier Transform (DFT)
void dft(complex double* signal, int N) {
    complex double* temp_signal = (complex double*)malloc(N * sizeof(complex double));
    if (temp_signal == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    for (int k = 0; k < N; k++) {
        temp_signal[k] = signal[k];
    }

    for (int k = 0; k < N; k++) {
        complex double sum = 0.0 + 0.0 * I;

        for (int n = 0; n < N; n++) {
            double angle = 2.0 * PI * k * n / N;
            complex double complex_exp = cos(angle) - I * sin(angle);
            sum += temp_signal[n] * complex_exp;
        }
        signal[k] = sum;
    }

    free(temp_signal);
}

// Function to compute the Inverse Discrete Fourier Transform (IDFT)
void idft(complex double* signal, int N) {
    complex double* temp_signal = (complex double*)malloc(N * sizeof(complex double));
    if (temp_signal == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    for (int k = 0; k < N; k++) {
        temp_signal[k] = signal[k];
    }

    for (int n = 0; n < N; n++) {
        complex double sum = 0.0 + 0.0 * I;

        for (int k = 0; k < N; k++) {
            double angle = 2.0 * PI * k * n / N;
            complex double complex_exp = cos(angle) + I * sin(angle);
            sum += temp_signal[k] * complex_exp;
        }
        signal[n] = sum / N; // Apply the scaling factor 1/N
    }

    free(temp_signal);
}

int main() {
    int N = 16;
    complex double original_signal[N];
    complex double transformed_signal[N];
    complex double reconstructed_signal[N];

    // Create a sample signal with two cosine waves
    for (int n = 0; n < N; n++) {
        original_signal[n] = cos(2 * PI * 1.0 * n / N) + 0.5 * cos(2 * PI * 4.0 * n / N);
    }

    printf("Original Signal (Time Domain):\n");
    for (int i = 0; i < N; i++) {
        printf("Signal[%d] = %lf\n", i, creal(original_signal[i]));
    }

    // Copy the original signal for the DFT operation
    for (int i = 0; i < N; i++) {
        transformed_signal[i] = original_signal[i];
    }

    // Compute the DFT
    dft(transformed_signal, N);

    printf("\nTransformed Signal (Frequency Domain):\n");
    for (int i = 0; i < N; i++) {
        double magnitude = cabs(transformed_signal[i]);
        double phase = carg(transformed_signal[i]) * 180 / PI;
        printf("Component %2d: Magnitude = %lf, Phase = %lf degrees\n", i, magnitude, phase);
    }

    // Copy the transformed signal for the IDFT operation
    for (int i = 0; i < N; i++) {
        reconstructed_signal[i] = transformed_signal[i];
    }

    // Compute the IDFT
    idft(reconstructed_signal, N);

    printf("\nReconstructed Signal (Time Domain) from IDFT:\n");
    for (int i = 0; i < N; i++) {
        printf("Signal[%d] = %lf\n", i, creal(reconstructed_signal[i]));
    }

    return 0;
}
