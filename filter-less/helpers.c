#include "helpers.h"
#include <math.h>

BYTE getSepiaTone(float rFactor, float gFactor, float bFactor, RGBTRIPLE pixel);
void getNearbyRGBSums(int imageHeight, int imageWidth, int upperBound, int lowerBound,
                      int leftBound, int rightBound, int *nearbyRGBSums,
                      RGBTRIPLE copyImage[imageHeight][imageWidth]);
int indexBeforeExist(int bound);
int indexAfterExist(int bound);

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

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    BYTE sepiaRed = 0;
    BYTE sepiaGreen = 0;
    BYTE sepiaBlue = 0;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            sepiaRed = getSepiaTone(0.393, 0.769, 0.189, image[i][j]);
            sepiaGreen = getSepiaTone(0.349, 0.686, 0.168, image[i][j]);
            sepiaBlue = getSepiaTone(0.272, 0.534, 0.131, image[i][j]);
            image[i][j].rgbtRed = sepiaRed;
            image[i][j].rgbtGreen = sepiaGreen;
            image[i][j].rgbtBlue = sepiaBlue;
        }
    }
    return;
}

BYTE getSepiaTone(float rFactor, float gFactor, float bFactor, RGBTRIPLE pixel)

{

    float redComponent = rFactor * pixel.rgbtRed;
    float greenComponent = gFactor * pixel.rgbtGreen;
    float blueComponent = bFactor * pixel.rgbtBlue;

    int sepiaTone = round(redComponent + greenComponent + blueComponent);

    if (sepiaTone > 255)
    {
        return 255;
    }

    return sepiaTone;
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

    int nearbyRGBSums[3] = {0, 0, 0};

    int previousRowIndex = 0;
    int nextRowIndex = 0;
    int previousColumnIndex = 0;
    int nextColumnIndex = 0;
    int pixelsIterated = 0;
    int blurBoxCoordinates[4]={0,0,0,0};

    for (int i = 0; i < height; i++)
    {
        // calculateRowIndexes()
        previousRowIndex = indexBeforeExist(i) * (i - 1);
        nextRowIndex = i + (1 * indexBeforeExist(height));
        for (int j = 0; j < width; j++)
        {
            previousColumnIndex = indexBeforeExist(j) * (j - 1);
            nextColumnIndex = j + (1 * indexBeforeExist(width));

            getNearbyRGBSums(height, width, previousRowIndex, nextRowIndex, previousColumnIndex,
                             nextColumnIndex, &nearbyRGBSums[0], copy);
            pixelsIterated =
                (nextRowIndex - previousRowIndex + 1) * (previousColumnIndex - nextColumnIndex + 1);

            image[i][j].rgbtRed = (int) round(nearbyRGBSums[0] / (float) (pixelsIterated));
            image[i][j].rgbtGreen = (int) round(nearbyRGBSums[1] / (float) (pixelsIterated));
            image[i][j].rgbtBlue = (int) round(nearbyRGBSums[2] / (float) (pixelsIterated));
        }
    }
    return;
}

void getNearbyRGBSums(int imageHeight, int imageWidth, int upperBound, int lowerBound,
                      int leftBound, int rightBound, int *nearbyRGBSums,
                      RGBTRIPLE copyImage[imageHeight][imageWidth])
{
    nearbyRGBSums[0] = 0;
    nearbyRGBSums[1] = 0;
    nearbyRGBSums[2] = 0;
    for (int i = upperBound; i < lowerBound + 1; i++)
    {
        for (int j = leftBound;j < rightBound + 1;j++)
        {
            nearbyRGBSums[0] += copyImage[i][j].rgbtRed;
            nearbyRGBSums[1] += copyImage[i][j].rgbtGreen;
            nearbyRGBSums[2] += copyImage[i][j].rgbtBlue;
        }
    }
}

int indexBeforeExist(int bound)
{
    return ((bound - 1) >= 0);
}

int indexAfterExist(int bound)
{
    return (j + 1) <= (bound - 1)
}
