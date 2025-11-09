#include <stdio.h>
#include <stdlib.h>
#include <cs50.h>

char* craftFilename(int fileNumber);

int intLen(int number);

char getDecimal(int decimalPoint, int number);

int main(int argc, char *argv[])
{
    // Accept only one line argument
    if (argc > 2)
    {
        printf("Please provide only the filename you want to investigate.\n");
        return 1;
    }

    // Open file for reading
    FILE *file;
    file = fopen(argv[1], "rb");

    if (file == NULL)
    {
        printf("Cannot read %s\n",argv[1]);
        return 1;
    }

    //
    typedef unsigned char BYTE;
    const int FAT_SYSTEM_BLOCK_SIZE = 512;
    BYTE block[FAT_SYSTEM_BLOCK_SIZE] = {0};
    BYTE jpegSign[4] = {0};

    // Extract the total number of bytes included in the memory
    fseek(file, 0, SEEK_END);
    int bytesToRead = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Determine the number of memory blocks to be read
    int blocksToRead = bytesToRead / sizeof(block);

    // Read and recover jpegs
    // int foundNewJPEG = 0;
    int blocksToCopy = 0;
    size_t freadResult= 0;
    size_t totalBlocksCopied = 0;
    int fileCount = 0;

    int totalBlocksRead = 2;
    fseek(file,1024,SEEK_CUR);
    while (totalBlocksRead < blocksToRead)
    {
        do
        {
            fseek(file,sizeof(block),SEEK_CUR);

            freadResult = fread(jpegSign,1,sizeof(jpegSign),file);

            fseek(file, (-1 * freadResult), SEEK_CUR);
            if ( (jpegSign[0] == 255) &&
                 (jpegSign[1] == 216) &&
                 (jpegSign[2] == 255) &&
                 ( (jpegSign[3]>223) &&
                   (jpegSign[3]<240)
                 )
               )
            {
                blocksToCopy ++;
                totalBlocksRead++;

                fseek(file, (-1 * sizeof(block) * (blocksToCopy)), SEEK_CUR);

                // foundNewJPEG = 1;
                break;

            }

            blocksToCopy ++;
            totalBlocksRead++;
            if (totalBlocksRead == blocksToRead)
            {
                fseek(file, (-1 * sizeof(block) * (blocksToCopy)), SEEK_CUR);
                break;
            }

        // } while 1(foundNewJPEG == 0);
        } while (1);

        FILE* newFile;
        char* filename = craftFilename(fileCount);
        // printf("%s\n",filename);
        newFile = fopen(filename,"a");
        if (newFile == NULL)
        {
            printf("Cannot create new file.\n");
            return 2;
        }
        free(filename);
        filename=NULL;
        void* storeJPEG = malloc( (blocksToCopy * sizeof(block) ) );
        freadResult = fread(storeJPEG,sizeof(block),blocksToCopy,file);
        if (freadResult != blocksToCopy)
        {
            printf("Cannot read JPEG\n");
            return 2;
        }

        totalBlocksCopied = fwrite(storeJPEG,sizeof(block),blocksToCopy,newFile);
        if (totalBlocksCopied != blocksToCopy)
        {
            printf("Cannot write JPEG data into new file\n");
            return 2;
        }
        fclose(newFile);

        free(storeJPEG);
        storeJPEG = NULL;

        fileCount++;
        blocksToCopy =0;
    }


    fclose(file);
    return 0;
}

char* craftFilename(int fileNumber)
{
    char* filename = malloc(8 * sizeof(char));
    snprintf(filename,8,"000.jpg");

    int fileNumberLength = intLen(fileNumber);
    int caretPosition = 3 - fileNumberLength;

    int decimalPoint = fileNumberLength;
    for (int i = caretPosition; i < 3;i++)
    {
        filename[i] = getDecimal(decimalPoint,fileNumber);
        decimalPoint --;
    }

    return filename;

}

int intLen(int number)
{
    int digitsCount = 0;
    while (number > 0)
    {
        number = number / 10  ;
        digitsCount ++;
    }

    return digitsCount;
}

char getDecimal(int decimalPoint, int number)
{
    // Enter if desired DecimalPoint is higher than 1
    for (int i = 0,N = decimalPoint -1 ; i < N ;i++)
    {
        number = number / 10;
    }

    return (char)(number % 10 + '0');
}


