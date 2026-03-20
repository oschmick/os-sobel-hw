#include <math.h>
#include <pthread.h>
#include <stdlib.h>
#include "sobel.h"

/** 
 * pthread-ready sobel filter function for a range of rows
 *
 * @param args Pointer to param struct, which contains the start and end row for the thread to work on
 */
void* sobel(void* args) {
    struct sobelParams *params = (struct sobelParams *) args;
    int start = params->start;
    int end = params->end;

    for (int i=start; i<end; i++) {
        for (int j=0; j<width; j++) {
            if (i == 0 || i == height-1) {
                output_image[i][j] = 0;
                continue;
            }
            if (j == 0 || j == width-1) {
                output_image[i][j] = 0;
                continue;
            }

            int upperLeft = input_image[i-1][j-1];
            int upperMid = input_image[i][j-1];
            int upperRight = input_image[i+1][j-1];
            int left = input_image[i-1][j];
            int mid = input_image[i][j];
            int right = input_image[i+1][j];
            int lowerLeft = input_image[i-1][j+1];
            int lowerMid = input_image[i][j+1];
            int lowerRight = input_image[i+1][j+1];

            int region[3][3] = {
                {upperLeft, upperMid, upperRight},
                {left, mid, right},
                {lowerLeft, lowerMid, lowerRight}
            };

            int hGradient = applyHorizontalKernel(region);
            int vGradient = applyVerticalKernel(region);

            double g = sqrt(pow(hGradient, 2) + pow(vGradient, 2));
            if (g > 255) {
                g = 255;
            }
            if (g < threshold) {
                g = 0;
            }
            output_image[i][j] = (int)g;
        }
    }
    return NULL;
}

/**
 * Applies the horizontal kernel to a region
 * 
 * @param region The 3x3 region
 * @return horizontal gradient
 */
int applyHorizontalKernel(int region[3][3]) {
    int gradient = 0;
    for (int i=0; i<3; i++) {
        for (int j=0; j<3; j++) {
            gradient += Kx[i][j] * region[i][j];
        }
    }
    return gradient;
}

/**
 * Applies the vertical kernel to a region
 * 
 * @param region The 3x3 region
 * @return vertical gradient
 */
int applyVerticalKernel(int region[3][3]) {
    int gradient = 0;
    for (int i=0; i<3; i++) {
        for (int j=0; j<3; j++) {
            gradient += Ky[i][j] * region[i][j];
        }
    }
    return gradient;
}

/**
 * Helper function to free input_image and output_image
 */
void freeInputOutputImageArrays() {
    // INPUT_IMAGE
    for (int i = 0; i < height; i++) {
        input_image[i] = NULL;
    }
    free(input_image);
    input_image = NULL;

    // OUTPUT_IMAGE
    for (int i = 0; i < height; i++) {
        free(output_image[i]);
        output_image[i] = NULL; 
    }
    free(output_image);
    output_image = NULL;
}

// Note: You have access to all the global variables here.