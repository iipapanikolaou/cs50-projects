// Modifies the volume of an audio file

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// Number of bytes in .wav header
const int HEADER_SIZE = 44;

// Number of SAMPLES per read
const int SAMPLES_TO_READ = 1;

// Declaring a BYTE structure
typedef uint8_t BYTE;

// Declaring a SANOKE strcture
typedef int16_t SAMPLE;

// Get the amplified 16bit signed integer version of a sample
SAMPLE refactorSample(SAMPLE wavSample, float factor);

int main(int argc, char *argv[])
{
    // Check command-line arguments
    if (argc != 4)
    {
        printf("Usage: ./volume input.wav output.wav factor\n");
        return 1;
    }

    // Open files and determine scaling factor
    FILE *input = fopen(argv[1], "rb");
    if (input == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    FILE *output = fopen(argv[2], "wb");
    if (output == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    float factor = atof(argv[3]);

    // Read all 44 bytes of header and write them on the output.wav
    BYTE wavHeader[HEADER_SIZE];

    size_t bytesRead = fread(wavHeader, sizeof(BYTE), HEADER_SIZE, input);
    if (bytesRead != (HEADER_SIZE))
    {
        printf("Encountered error during WAV header reading\n");
        return 2;
    }

    size_t bytesWritten = fwrite(wavHeader, sizeof(BYTE), HEADER_SIZE, output);
    if (bytesWritten != (HEADER_SIZE))
    {
        printf("Encountered error during WAV header writing\n");
        return 3;
    }

    // Start to read samples, one SAMPLE(2 bytes) at a time
    SAMPLE wavSample = 0;
    SAMPLE amplifiedSample = 0;

    while (fread(&wavSample, sizeof(SAMPLE), SAMPLES_TO_READ, input) != 0)
    {
        amplifiedSample = refactorSample(wavSample, factor);
        fwrite(&amplifiedSample, sizeof(SAMPLE), SAMPLES_TO_READ, output);
    }

    if (ferror(input) != 0)
    {
        printf("Error encountered during reading .wav data section");
        return 4;
    }

    fclose(input);
    fclose(output);

    return 0;
}

SAMPLE refactorSample(SAMPLE wavSample, float factor)
{
    if (wavSample * factor > 32767)
    {
        return 32767;
    }
    if (wavSample * factor < -32768)
    {
        return (-32768);
    }

    return ((SAMPLE) (wavSample * factor));
}
