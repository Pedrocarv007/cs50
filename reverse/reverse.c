#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "wav.h"
typedef struct
{
    int16_t left;
    int16_t right;
} BLOCK_TYPE;

int check_format(WAVHEADER header);
int get_block_size(WAVHEADER header);

const int HEADER_SIZE = 44;
char *s;
int main(int argc, char *argv[])
{
    // Ensure proper usage
    // TODO #1
    if (argc != 3)
    {
        printf("Usage: ./reverse input output\n");
        return 1;
    }
    s = argv[1];
    // Open input file for reading
    // TODO #2
    FILE *input = fopen(s, "r");
    if (input == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    // Read header
    // TODO #3
    WAVHEADER h;
    fread(&h, HEADER_SIZE, 1, input);

    // Use check_format to ensure WAV format
    // TODO #4
    if (check_format(h) == 1)
    {
        return 1;
    }

    // Open output file for writing
    // TODO #5
    FILE *output = fopen(argv[2], "w");
    if (output == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    // Write header to file
    // TODO #6
    fwrite(&h, HEADER_SIZE, 1, output);

    // Use get_block_size to calculate size of block
    // TODO #7
    get_block_size(h);

    // Write reversed audio to file
    // TODO #8
    int num_blocks = h.subchunk2Size / (h.bitsPerSample / 8 * h.numChannels);

    BLOCK_TYPE blocks[num_blocks];

    for (int i = 0; i < num_blocks; i++)
    {
        fread(&blocks[i], sizeof(BLOCK_TYPE), 1, input);
    }

    for (int i = num_blocks - 1; i >= 0; i--)
    {
        fwrite(&blocks[i], sizeof(BLOCK_TYPE), 1, output);
    }
    fclose(output);
    fclose(input);
}

int check_format(WAVHEADER header)
{
    // TODO #4
    FILE *file = fopen(s, "r");
    if (file == NULL)
    {
        return 1;
    }
    char buffer[4];
    fread(buffer, sizeof(char), 4, file);
    if (strncmp(buffer, "RIFF", 4) == 0)
    {
        fclose(file);
        return 0;
    }
    return 1;
}

int get_block_size(WAVHEADER header)
{
    // TODO #7
    int block_size = header.blockAlign;

    return block_size;
}