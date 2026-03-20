#define BLACK 0
#define WHITE 255

// These globals are declared here, but defined externally in another .c file
extern unsigned char **input_image;
extern unsigned char **output_image;
extern unsigned char threshold;
extern int width, height;
extern int num_threads;
extern int Kx[3][3];
extern int Ky[3][3];

// Thread function argument
struct sobelParams {
    int start;
    int end;
};

// Function declarations
void* sobel(void* args);
int applyHorizontalKernel(int region[3][3]);
int applyVerticalKernel(int region[3][3]);
void freeInputOutputImageArrays();