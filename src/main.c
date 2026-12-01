#include <header.h>

int main(void)
{
    int r;
    int c;

    printf("Enter the number of rows: ");
    if (scanf("%d", &r) != 1 || r < 0) {
        fprintf(stderr, "Invalid row count.\n");
        return 1;
    }

    printf("Enter the number of columns: ");
    if (scanf("%d", &c) != 1 || c < 0) {
        fprintf(stderr, "Invalid column count.\n");
        return 1;
    }

    size_t cell_count = (size_t)r * (size_t)c;

    uint8_t  *input_matrix = cell_count ? malloc(cell_count * sizeof(uint8_t)) : NULL;
    double *output_matrix = NULL;

    if (cell_count != 0 && input_matrix == NULL) {
        fprintf(stderr, "Unable to allocate the matrix.\n");
        return 1;
    }

    printf("Enter the matrix values (integers from 0 to 255):\n");
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            int value;
            // %d reads the integer; %*[,] skips a trailing comma if present
            if (scanf("%d", &value) != 1 || value < 0 || value > 255) {
                fprintf(stderr, "Invalid value; enter an integer from 0 to 255.\n");
                free(input_matrix);
                return 1;
            }
            scanf("%*[,]"); // Discards comma after the number
            input_matrix[(size_t)i * (size_t)c + (size_t)j] = (uint8_t)value;
        }
    }

    if (cell_count > 0) {
        output_matrix = imgCvtGrayIntToDouble((size_t)r, (size_t)c, input_matrix);
        if (output_matrix == NULL) {
            fprintf(stderr, "Assembly allocation failed.\n");
            free(input_matrix);
            return 1;
        }
    }

    printf("\nMatrix converted from integer to floating point ratio:\n");
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            printf("%.2f ", output_matrix[(size_t)i * (size_t)c + (size_t)j]);
        }
        printf("\n");
    }

    free(input_matrix);
    free(output_matrix);
    return 0;
}