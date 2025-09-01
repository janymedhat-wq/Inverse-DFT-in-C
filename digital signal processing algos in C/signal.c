#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Performs a Finite Impulse Response (FIR) filtering operation.
 *
 * This function convolves an input signal with the given filter coefficients
 * to produce a filtered output signal.
 *
 * @param input The input signal array.
 * @param output The output array where the filtered signal will be stored.
 * @param coefficients The array of filter coefficients (the impulse response).
 * @param input_length The number of samples in the input signal.
 * @param num_coefficients The number of filter coefficients.
 */
void fir_filter(const double *input, double *output, const double *coefficients, int input_length, int num_coefficients)
{
    // The length of the output signal is input_length + num_coefficients - 1
    int output_length = input_length + num_coefficients - 1;

    // Initialize output array to zero
    memset(output, 0, output_length * sizeof(double));

    // Perform the convolution sum
    for (int n = 0; n < output_length; n++)
    {
        for (int k = 0; k < num_coefficients; k++)
        {
            // Check for valid input signal indices
            if (n - k >= 0 && n - k < input_length)
            {
                output[n] += coefficients[k] * input[n - k];
            }
        }
    }
}

int main()
{
    // Define a sample input signal
    double input_signal[] = {1.0, 2.0, 3.0, 4.0, 5.0, 4.0, 3.0, 2.0, 1.0};
    int input_length = sizeof(input_signal) / sizeof(input_signal[0]);

    // Define filter coefficients for a simple 3-point moving average filter
    double fir_coefficients[] = {1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0};
    int num_coefficients = sizeof(fir_coefficients) / sizeof(fir_coefficients[0]);

    // Determine the length of the output signal
    int output_length = input_length + num_coefficients - 1;

    // Allocate memory for the output signal
    double *output_signal = (double *)malloc(output_length * sizeof(double));
    if (output_signal == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Call the FIR filter function
    fir_filter(input_signal, output_signal, fir_coefficients, input_length, num_coefficients);

    // Print the results
    printf("Input Signal:\n");
    for (int i = 0; i < input_length; i++)
    {
        printf("%lf ", input_signal[i]);
    }

    printf("\n\nFilter Coefficients:\n");
    for (int i = 0; i < num_coefficients; i++)
    {
        printf("%lf ", fir_coefficients[i]);
    }

    printf("\n\nOutput (Filtered) Signal:\n");
    for (int i = 0; i < output_length; i++)
    {
        printf("%lf ", output_signal[i]);
    }
    printf("\n");

    // Free allocated memory
    free(output_signal);

    return 0;
}
