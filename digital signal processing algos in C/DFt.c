#include <stdio.h>
#include <math.h>
#include <complex.h>
#include <stdlib.h>

#define PI 3.14159265358979323846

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

int main() {
    int N = 16;
    complex double signal[N];
    for (int n = 0; n < N; n++) {
        signal[n] = cos(2 * PI * 1.0 * n / N) + 0.5 * cos(2 * PI * 4.0 * n / N);
    }

    printf("Original Signal (Time Domain):\n");
    for (int i = 0; i < N; i++) {
        printf("Signal[%d] = %lf\n", i, creal(signal[i]));
    }

    dft(signal, N);

    printf("\nTransformed Signal (Frequency Domain):\n");
    for (int i = 0; i < N; i++) {
        double magnitude = cabs(signal[i]);
        double phase = carg(signal[i]) * 180 / PI;
        printf("Component %2d: Magnitude = %lf, Phase = %lf degrees\n", i, magnitude, phase);
    }

    return 0;
}
