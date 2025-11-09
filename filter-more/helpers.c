#include "helpers.h"
#include <math.h>
#include <stdio.h>

RGBTRIPLE calculateKernel(int layeredHeight, int layeredWidth, int pixelRow, int pixelColumn,
                          RGBTRIPLE copy[layeredHeight][layeredWidth]);
int capRGBValue (int value);

RGBTRIPLE getBlurredValue(int imageHeight, int imageWidth, int currentRow, int currentCol, RGBTRIPLE copyOfImage[imageHeight][imageWidth]);

// int indexAfterExist(int bound);

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    int rgbMean = 0;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            rgbMean = (int) round(
                (image[i][j].rgbtBlue + image[i][j].rgbtGreen + image[i][j].rgbtRed) / 3.0);

            image[i][j].rgbtBlue = rgbMean;
            image[i][j].rgbtGreen = rgbMean;
            image[i][j].rgbtRed = rgbMean;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    int centerPixelndex = (int) (width / 2.0);
    int leftRed = 0;
    int leftGreen = 0;
    int leftBlue = 0;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < centerPixelndex; j++)
        {
            leftRed = image[i][j].rgbtRed;
            leftGreen = image[i][j].rgbtGreen;
            leftBlue = image[i][j].rgbtBlue;

            image[i][j].rgbtRed = image[i][width - (j + 1)].rgbtRed;
            image[i][j].rgbtGreen = image[i][width - (j + 1)].rgbtGreen;
            image[i][j].rgbtBlue = image[i][width - (j + 1)].rgbtBlue;

            image[i][width - (j + 1)].rgbtRed = leftRed;
            image[i][width - (j + 1)].rgbtGreen = leftGreen;
            image[i][width - (j + 1)].rgbtBlue = leftBlue;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    // Declare a copy of the original image
    RGBTRIPLE copy[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = getBlurredValue (height,width,i,j,copy);
        }
    }
    return;
}

RGBTRIPLE getBlurredValue(int imageHeight, int imageWidth, int currentRow, int currentCol, RGBTRIPLE copyOfImage[imageHeight][imageWidth])
{
    struct pixelFormat {
        int blue;
        int green;
        int red;
    };

    int startRow = (currentRow - 1) + (1 * (currentRow - 1 < 0));
    int startCol = (currentCol - 1) + (1 * (currentCol - 1 < 0));
    int endRow = (currentRow + 1) - (1 * (currentRow + 1 == imageHeight));
    int endCol = (currentCol + 1) - (1 * (currentCol + 1 == imageWidth));

    struct pixelFormat sumRGB= {0,0,0};
    int countPixels=0;
    for (int i = startRow; i<endRow+1;i++)
    {
        for (int j = startCol; j<endCol+1;j++)
        {
            sumRGB.blue += copyOfImage[i][j].rgbtBlue;
            sumRGB.green += copyOfImage[i][j].rgbtGreen;
            sumRGB.red += copyOfImage[i][j].rgbtRed;

            countPixels ++;
        }
    }

    int blurredBlue = (int) round((sumRGB.blue / (float)countPixels));
    int blurredGreen = (int) round((sumRGB.green / (float)countPixels));
    int blurredRed = (int) round((sumRGB.red / (float)countPixels));

    blurredBlue -= (blurredBlue - 255) * (blurredBlue > 255);
    blurredGreen -= (blurredBlue - 255) * (blurredBlue > 255);
    blurredRed -= (blurredBlue - 255) * (blurredBlue > 255);

    RGBTRIPLE blurredPixel = {blurredBlue,blurredGreen,blurredRed};

    return blurredPixel;
}

// int indexAfterExist(int bound)
// {
//     return (j + 1) <= (bound - 1);
// }

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{


    RGBTRIPLE blackPixel = {0, 0, 0};

    // A copy of the original image, concatenated in a layer of black cells
    RGBTRIPLE imageLayered[height + 2][width + 2];

    for (int col = 0; col < (width + 2); col++)
    {
        imageLayered[0][col] = blackPixel;
        imageLayered[height + 1][col] = blackPixel;
    }
    for (int row = 0; row < (height + 2); row++)
    {
        imageLayered[row][0] = blackPixel;
        imageLayered[row][width + 1] = blackPixel;
    }

    for (int row = 1; row < (height + 1); row++)
    {
        for (int col = 1; col < (width + 1); col++)
        {
            imageLayered[row][col] = image[row-1][col-1];
        }
    }

// Create a copy of the bordered image
    RGBTRIPLE copyimageLayered[height+2][width+2];
    for (int row = 0; row < height + 2; row++)
    {
        for (int col = 0; col < width + 2; col++)
        {
            copyimageLayered[row][col] = imageLayered[row][col];
        }
    }

    //Update layered image based on the values of the copy of the bordered image
    for (int imageRow = 1; imageRow < height+1; imageRow++)
    {
        for (int imageColumn = 1; imageColumn < width+1; imageColumn++)
        {
            imageLayered[imageRow][imageColumn] =
                calculateKernel(height+2, width+2, imageRow, imageColumn, copyimageLayered);
        }
    }

// Remove black pixel padding
    for (int row = 1; row < height + 1; row++)
    {
        for (int col = 1; col < width + 1; col++)
        {
            image[row-1][col-1] = imageLayered[row][col];
        }
    }


    return;
}

RGBTRIPLE calculateKernel(int layeredHeight, int layeredWidth, int pixelRow, int pixelColumn,
                          RGBTRIPLE copy[layeredHeight][layeredWidth])
{
    struct sobelGridVal
    {
        int redVal;
        int greenVal;
        int blueVal;
    };

    struct sobelGridArr
    {
        int redVal[9];
        int greenVal[9];
        int blueVal[9];
    };

    struct sobelGridArr pixelGrid;

    int neighborRow = 0;
    int neighborColumn = 0;
    int pixelGridItem = 0;

    for (int offsetRow = -1; offsetRow < 2; offsetRow++)
    {
        neighborRow = pixelRow + offsetRow;
        for (int offsetColumn = -1; offsetColumn < 2; offsetColumn++)
        {
            neighborColumn = pixelColumn + offsetColumn;
            pixelGridItem = 3 * (offsetRow + 1) + (offsetColumn + 1);

            pixelGrid.redVal[pixelGridItem] = copy[neighborRow][neighborColumn].rgbtRed;
            pixelGrid.greenVal[pixelGridItem] = copy[neighborRow][neighborColumn].rgbtGreen;
            pixelGrid.blueVal[pixelGridItem] = copy[neighborRow][neighborColumn].rgbtBlue;
        }
    }

    struct sobelGridVal xSum = {0,0,0};
    struct sobelGridVal ySum = {0,0,0};
    int xWeights[9] = {-1, 0, 1, -2, 0, 2, -1, 0, 1};
    int yWeights[9] = {-1, -2, -1, 0, 0, 0, 1, 2, 1};

    for (int i = 0; i < 9; i++)
    {
        xSum.redVal += xWeights[i] * pixelGrid.redVal[i];
        xSum.greenVal += xWeights[i] * pixelGrid.greenVal[i];
        xSum.blueVal += xWeights[i] * pixelGrid.blueVal[i];

        ySum.redVal += yWeights[i] * pixelGrid.redVal[i];
        ySum.greenVal += yWeights[i] * pixelGrid.greenVal[i];
        ySum.blueVal += yWeights[i] * pixelGrid.blueVal[i];
    }

    struct sobelGridVal sobelValues = {0,0,0};
    sobelValues.redVal = (int) round(sqrt(pow(xSum.redVal, 2) + pow(ySum.redVal, 2)));
    sobelValues.greenVal = (int) round(sqrt(pow(xSum.greenVal, 2) + pow(ySum.greenVal, 2)));
    sobelValues.blueVal = (int) round(sqrt(pow(xSum.blueVal, 2) + pow(ySum.blueVal, 2)));


    sobelValues.redVal = capRGBValue(sobelValues.redVal);
    sobelValues.greenVal = capRGBValue(sobelValues.greenVal);
    sobelValues.blueVal = capRGBValue(sobelValues.blueVal);



    RGBTRIPLE sobelPixel = {sobelValues.blueVal, sobelValues.greenVal, sobelValues.redVal};
    return sobelPixel;
}

int capRGBValue (int value)
{
    if( value > 255)
    {
        value = 255;
    }

    return value;
}
