#include <stdio.h>
#include <stdlib.h>

// Function to perform a 2D convolution on an image.
// The image and kernel are represented as 1D arrays for simplicity.
// The function assumes a square kernel and an output image smaller than the input.
// Parameters:
//   input:       A pointer to the input image data (1D array).
//   output:      A pointer to the output image data (1D array).
//   width:       The width of the input image.
//   height:      The height of the input image.
//   kernel:      A pointer to the kernel data (1D array).
//   kernelSize:  The size of the square kernel (e.g., 3 for a 3x3 kernel).
void convolve2D(int* input, int* output, int width, int height, int* kernel, int kernelSize) {
    // Calculate the half-size of the kernel. This is used to center the kernel on each pixel.
    int halfKernel = kernelSize / 2;

    // Loop through each pixel of the output image.
    // The loops start from halfKernel and end before width - halfKernel and height - halfKernel
    // to avoid accessing out-of-bounds memory.
    for (int y = halfKernel; y < height - halfKernel; y++) {
        for (int x = halfKernel; x < width - halfKernel; x++) {
            int sum = 0; // Initialize the sum for the current pixel.

            // Inner loops to iterate over the kernel and the corresponding pixels in the input image.
            for (int ky = 0; ky < kernelSize; ky++) {
                for (int kx = 0; kx < kernelSize; kx++) {
                    // Calculate the coordinates of the pixel in the input image
                    // that corresponds to the current kernel element.
                    int pixelX = x + kx - halfKernel;
                    int pixelY = y + ky - halfKernel;

                    // Get the value of the kernel element.
                    int kernelValue = kernel[ky * kernelSize + kx];

                    // Multiply the pixel value by the kernel value and add to the sum.
                    sum += input[pixelY * width + pixelX] * kernelValue;
                }
            }

            // Store the result in the output image.
            // The output image is smaller, so we adjust the coordinates.
            output[(y - halfKernel) * (width - 2 * halfKernel) + (x - halfKernel)] = sum;
        }
    }
}

// Function to print a 2D image represented as a 1D array.
void printImage(int* image, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            printf("%4d ", image[y * width + x]);
        }
        printf("\n");
    }
}

int main() {
    // Define a sample 5x5 image.
    int imageWidth = 5;
    int imageHeight = 5;
    int image[] = {
        10, 20, 30, 40, 50,
        60, 70, 80, 90, 10,
        20, 30, 40, 50, 60,
        70, 80, 90, 10, 20,
        30, 40, 50, 60, 70
    };

    // Define a 3x3 kernel (e.g., an edge detection kernel).
    int kernelSize = 3;
    int kernel[] = {
        -1, -1, -1,
        -1,  8, -1,
        -1, -1, -1
    };
    int outputWidth = imageWidth - 2 * (kernelSize / 2);
    int outputHeight = imageHeight - 2 * (kernelSize / 2);
    int* output = (int*)malloc(outputWidth * outputHeight * sizeof(int));
    if (output == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    printf("Original Image (%dx%d):\n", imageWidth, imageHeight);
    printImage(image, imageWidth, imageHeight);

    printf("\nKernel (%dx%d):\n", kernelSize, kernelSize);
    printImage(kernel, kernelSize, kernelSize);

    // Perform the convolution.
    convolve2D(image, output, imageWidth, imageHeight, kernel, kernelSize);
     printf("\nConvolved Image (%dx%d):\n", outputWidth, outputHeight);
    printImage(output, outputWidth, outputHeight);
    free(output);

    return 0;
}
