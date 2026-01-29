#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: ,/recover IMAGE\n");
        return 1;
    }
    char *infile = argv[1];

    FILE *inptr = fopen(infile, "r");
    if (inptr == NULL)
    {
        printf("Could not open %s.\n", infile);
        return 1;
    }

    uint8_t buffer[512];

    fread(buffer, sizeof(uint8_t), 512, inptr);
    FILE *current_file = NULL;
    int file_number = 0;
    char *filename = malloc(8);

    while (fread(buffer, sizeof(uint8_t), 512, inptr) == 512)
    {
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff && (buffer[3] & 0xf0) == 0xe0)
        {
            if (current_file != NULL)
            {
                fclose(current_file);
            }

            sprintf(filename, "%03i.jpg", file_number);
            current_file = fopen(filename, "w");
            file_number++;
        }

        if (current_file != NULL)
        {
            fwrite(buffer, sizeof(uint8_t), 512, current_file);
        }
    }

    fclose(current_file);
    free(filename);
    fclose(inptr);
}