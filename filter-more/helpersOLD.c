#include "helpers.h"
#include <stdio.h>
#include <math.h>

RGBTRIPLE calculateKernel(int Height,int Width,int pixelRow,int pixelColumn,RGBTRIPLE copy[Height][Width]);
int isOutOfBounds(int number,int UBound);

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    // Create an exact copy of the image
    RGBTRIPLE copy[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    // // Declare Gx and Gy weights
    // const int xWeights[3][3] = {{-1, 0, 1},{-2, 0, 2},{-1, 0, 1}};
    // const int yWeights[3][3] = {{-1, -2, -1},{0, 0, 0},{1, 2, 1}};

    // int test=0;
    for (int imageRow=0;imageRow<height;imageRow++)
    {
        for(int imageColumn=0;imageColumn<width;imageColumn++)
        {
            image[imageRow][imageColumn]=calculateKernel(height,width,imageRow,imageColumn,copy);

        }
    }

    // printf("%i",test);

    return 0;
}

RGBTRIPLE calculateKernel(int Height,int Width,int pixelRow,int pixelColumn,RGBTRIPLE copy[Height][Width])
{
    struct sobelGridVal {
        int redVal;
        int greenVal;
        int blueVal;
    };

    struct sobelGridArr {
    int redVal[9];
    int greenVal[9];
    int blueVal[9];
    };

    struct sobelGridArr pixelGrid;

    int rowOutOfBounds = 0;
    int columnOutOfBounds = 0;
    int neighborRow =0 ;
    int neighborColumn =0;

    for (int offsetRow = -1; offsetRow<2; offsetRow ++)
    {
        neighborRow = pixelRow + offsetRow;
        if (isOutOfBounds(neighborRow ,Height))
        {
            for (int z=0;z<3;z++)
            {
                pixelGrid.redVal[3*i + z] = 0;
                pixelGrid.greenVal[3*i + z] = 0;
                pixelGrid.blueVal[3*i + z] = 0;
            }
            continue;
        }

        for (int offsetColumn = -1; joffsetColumn<2; offsetColumn++)
        {
            neighborColumn = pixelColumn + offsetColumn;
            if (isOutOfBounds(neighborColumn ,Height))
            {
                pixelGrid.redVal[3*i + j] = 0;
                pixelGrid.greenVal[3*i + j] = 0;
                pixelGrid.blueVal[3*i + j] = 0;
                continue;
            }

                pixelGrid.redVal[3*i + j] = copy[pixelRow][pixelColumn].rgbtRed;
                pixelGrid.greenVal[3*i + j] = copy[pixelRow][pixelColumn].rgbtGreen;
                pixelGrid.blueVal[3*i + j] = copy[pixelRow][pixelColumn].rgbtBlue;
        }
    }

    struct sobelGridVal xSum;
    struct sobelGridVal ySum;
    int xWeights[9] = {-1, 0, 1,-2, 0, 2,-1, 0, 1};
    int yWeights[9] = {-1, -2, -1,0, 0, 0,1, 2, 1};

    for (int i=0;i<9;i++)
    {
        xSum.redVal += xWeights[i] * pixelGrid.redVal[i];
        xSum.greenVal += xWeights[i] * pixelGrid.greenVal[i];
        xSum.blueVal += xWeights[i] * pixelGrid.blueVal[i];

        ySum.redVal += yWeights[i] * pixelGrid.redVal[i];
        ySum.greenVal += yWeights[i] * pixelGrid.greenVal[i];
        ySum.blueVal += yWeights[i] * pixelGrid.blueVal[i];
    }

    struct sobelGridVal sobelValues;

    sobelValues.redVal =  (int)sqrt(pow(xSum.redVal,2) + pow(ySum.redVal,2));
    sobelValues.greenVal = (int)sqrt(pow(xSum.greenVal,2) + pow(ySum.greenVal,2));
    sobelValues.blueVal = (int)sqrt(pow(xSum.blueVal,2) + pow(ySum.blueVal,2));

    if (sobelValues.redVal >255)
    {
        sobelValues.redVal = 255;
    }

    if (sobelValues.greenVal >255)
    {
        sobelValues.greenVal = 255;
    }

    if (sobelValues.blueVal >255)
    {
        sobelValues.blueVal = 255;
    }

    RGBTRIPLE sobelPixel;

    sobelPixel.rgbtRed = sobelValues.redVal;
    sobelPixel.rgbtGreen = sobelValues.greenVal;
    sobelPixel.rgbtBlue = sobelValues.blueVal;

    return sobelPixel;

}

int isOutOfBounds(int number,int UBound)
{
    //Base 0 logical test
    if ((number < 0 )|| (number >=UBound))
    {
        return 1;
    }

    return 0;
}
