#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <string.h>

#define PI 3.14159265358979323846
int next_power_of_2(int n)
{
    int p = 1;
    while (p < n)
    {
        p <<= 1;
    }
    return p;
}
void fft(complex double *signal, int N, int inverse)
{
    // Check if the signal size is a power of 2.
    if ((N > 0) && ((N & (N - 1)) != 0))
    {
        printf("Error: Signal size must be a power of 2 for this FFT implementation.\n");
        return;
    }

    // Bit-reversal permutation: Reorders the signal for the in-place FFT algorithm.
    for (int i = 1, j = 0; i < N; i++)
    {
        int bit = N >> 1;
        while (j & bit)
        {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j)
        {
            complex double temp = signal[i];
            signal[i] = signal[j];
            signal[j] = temp;
        }
    }

    // Main butterfly loops
    for (int len = 2; len <= N; len <<= 1)
    {
        double angle_sign = inverse ? 1.0 : -1.0;
        double angle = 2.0 * PI / len * angle_sign;
        complex double wlen = cos(angle) + I * sin(angle);

        for (int i = 0; i < N; i += len)
        {
            complex double w = 1.0;
            for (int j = 0; j < len / 2; j++)
            {
                complex double u = signal[i + j];
                complex double v = signal[i + j + len / 2] * w;
                signal[i + j] = u + v;
                signal[i + j + len / 2] = u - v;
                w *= wlen;
            }
        }
    }

    // Apply scaling for IFFT
    if (inverse)
    {
        for (int i = 0; i < N; i++)
        {
            signal[i] /= N;
        }
    }
}

// Function to perform convolution using the FFT algorithm.
// This implements the convolution theorem: convolution in the time domain
// is equivalent to element-wise multiplication in the frequency domain.
void fft_convolution(double *x, int x_len, double *h, int h_len, double *y)
{
    // The length of the convolution result is x_len + h_len - 1.
    int conv_len = x_len + h_len - 1;

    // Pad the signals to the next power of 2 for efficient FFT computation.
    int N = next_power_of_2(conv_len);

    complex double *x_padded = (complex double *)calloc(N, sizeof(complex double));
    complex double *h_padded = (complex double *)calloc(N, sizeof(complex double));
    if (x_padded == NULL || h_padded == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    // Copy input signals into padded complex arrays.
    for (int i = 0; i < x_len; i++)
    {
        x_padded[i] = x[i];
    }
    for (int i = 0; i < h_len; i++)
    {
        h_padded[i] = h[i];
    }

    // Perform FFT on both padded signals.
    fft(x_padded, N, 0);
    fft(h_padded, N, 0);

    // Multiply the transformed signals in the frequency domain.
    complex double *Y_freq = (complex double *)malloc(N * sizeof(complex double));
    if (Y_freq == NULL)
    {
        printf("Memory allocation failed!\n");
        free(x_padded);
        free(h_padded);
        return;
    }
    for (int i = 0; i < N; i++)
    {
        Y_freq[i] = x_padded[i] * h_padded[i];
    }

    // Perform IFFT to get the convolution result in the time domain.
    fft(Y_freq, N, 1);

    // Copy the real part of the result to the output array.
    for (int i = 0; i < conv_len; i++)
    {
        y[i] = creal(Y_freq[i]);
    }

    // Free all dynamically allocated memory.
    free(x_padded);
    free(h_padded);
    free(Y_freq);
}

int main()
{
    double signal_x[] = {1.0, 2.0, 3.0, 4.0};
    int x_len = sizeof(signal_x) / sizeof(signal_x[0]);

    double kernel_h[] = {0.5, 0.5};
    int h_len = sizeof(kernel_h) / sizeof(kernel_h[0]);

    int conv_len = x_len + h_len - 1;
    double *result = (double *)malloc(conv_len * sizeof(double));
    if (result == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Perform FFT convolution
    fft_convolution(signal_x, x_len, kernel_h, h_len, result);

    printf("Input Signal (x):\n");
    for (int i = 0; i < x_len; i++)
    {
        printf("%f ", signal_x[i]);
    }

    printf("\n\nKernel (h):\n");
    for (int i = 0; i < h_len; i++)
    {
        printf("%f ", kernel_h[i]);
    }

    printf("\n\nResult of Convolution (y):\n");
    for (int i = 0; i < conv_len; i++)
    {
        printf("%f ", result[i]);
    }
    printf("\n");

    free(result);
    return 0;
}