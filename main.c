#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "sobel.h"
#include "rtclock.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

// Sobel kernels
int Kx[3][3] = {
    {-1, 0, 1},
    {-2, 0, 2},
    {-1, 0, 1}
};

int Ky[3][3] = {
    {-1, -2, -1},
    { 0,  0,  0},
    { 1,  2,  1}
};

// Globals: Image and threading data
unsigned char **input_image;
unsigned char **output_image;
unsigned char threshold = 127;
int width, height;
int num_threads;

/**
 * Main method
 */
int main(int argc, char *argv[]) {
    if (argc < 4) {
        printf("Usage: ./sobel <input-file> <num-threads (>= 1)> <threshold (0-255)>\n");
        return -1;
    }

    char *filename = argv[1];
    FILE *file;
    if ((file = fopen(filename, "r")) != NULL) {
        fclose(file);
    } else {
        printf("Error: can't fopen file does not exist\n");
        return -1;
    }

    num_threads = atoi(argv[2]);
    if (num_threads <= 0) {
        printf("Number of threads is invalid: <num-threads (>= 1)>\n");
        return -1;
    }

    threshold = atoi(argv[3]);
    if (threshold < 0 || threshold > 255) {
        printf("Threshold is invalid: <threshold (0-255)>\n");
        return -1;
    }

    // Read image file into array a 1D array (see assignment write-up)
    unsigned char *data = stbi_load(filename, &width, &height, NULL, 1);

    printf("Loaded %s. Height=%d, Width=%d\n", filename, height, width);

    // Map 1D array to 2D array
    input_image = (unsigned char**) malloc(sizeof(unsigned char*) * height);
    for (int i = 0; i < height; i++) {
        input_image[i] = &data[i * width];
    }

    output_image = malloc(sizeof(unsigned char*) * height);
    for (int i = 0; i < height; i++) {
      output_image[i] = malloc(sizeof(int) * width);
    }

    // Start clocking!
    double startTime, endTime;
    startTime = rtclock();

    // Prepare and create threads
    int numRows = (height + num_threads - 1) / num_threads;
    
    pthread_t *threads = malloc(num_threads*sizeof(pthread_t));
    struct sobelParams *args = malloc(num_threads*sizeof(struct sobelParams));
    
    int start = 0;
    for (int i=0; i<num_threads; i++) {
        args[i].start = start;
        args[i].end = start + numRows;

        if (args[i].end > height) {
            args[i].end = height;
        }

        pthread_create(&threads[i], NULL, sobel, &args[i]);

        start += numRows;
    }

    // Wait for threads to finish
    for (int i=0; i<num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // End clocking!
    endTime = rtclock();
    printf("Time taken (thread count = %d): %.6f sec\n", num_threads, (endTime - startTime));

    // Save the file!
    unsigned char *array1D = malloc(width * height * sizeof(unsigned char));
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            array1D[i * width + j] = output_image[i][j];
        }
    }

    char *dot_pos = strrchr(filename, '.');
    if (dot_pos != NULL && dot_pos != filename && *(dot_pos - 1) != '/' && *(dot_pos - 1) != '\\') {
        *dot_pos = '\0';
    }
    strcat(filename, "-sobel.jpg");
    stbi_write_jpg(filename, width, height, 1, array1D, 80);
    printf("Saved as %s\n", filename);

    // Free allocated memory
    freeInputOutputImageArrays();
    free(data);
    free(array1D);
    free(threads);
    free(args);

    return 0;
}
