#include "helpers.h"
#include <math.h>
#include <stdio.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    int r = 0;
    int g = 0;
    int b = 0;
    float aver = 0.0;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            r = image[i][j].rgbtRed;
            g = image[i][j].rgbtGreen;
            b = image[i][j].rgbtBlue;
            aver = (r + g + b) / 3.0;

            image[i][j].rgbtRed = round(aver);
            image[i][j].rgbtGreen = round(aver);
            image[i][j].rgbtBlue = round(aver);
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{

    RGBTRIPLE ima;
    int s = width - 1;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            ima.rgbtRed = image[i][j].rgbtRed;
            ima.rgbtGreen = image[i][j].rgbtGreen;
            ima.rgbtBlue = image[i][j].rgbtBlue;

            image[i][j].rgbtRed = image[i][s].rgbtRed;
            image[i][s].rgbtRed = ima.rgbtRed;

            image[i][j].rgbtGreen = image[i][s].rgbtGreen;
            image[i][s].rgbtGreen = ima.rgbtGreen;

            image[i][j].rgbtBlue = image[i][s].rgbtBlue;
            image[i][s].rgbtBlue = ima.rgbtBlue;

            s--;
        }

        s = width - 1;
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    float averr = 0.0;
    float averg = 0.0;
    float averb = 0.0;
    int couter = 0;
    RGBTRIPLE ima[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            ima[i][j] = image[i][j];

            // create group of 3x3
            for (int g = -1; g <= 1; g++)
            {
                for (int s = -1; s <= 1; s++)
                {
                    if (i + g >= 0 && i + g < height && j + s >= 0 && j + s < width)
                    {
                        averr = averr + image[i + g][j + s].rgbtRed;
                        averg = averg + image[i + g][j + s].rgbtGreen;
                        averb = averb + image[i + g][j + s].rgbtBlue;

                        couter++;
                    }
                }
                ima[i][j].rgbtRed = round(averr / couter);
                ima[i][j].rgbtGreen = round(averg / couter);
                ima[i][j].rgbtBlue = round(averb / couter);
            }
            couter = 0;
            averr = 0.0;
            averg = 0.0;
            averb = 0.0;
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = ima[i][j];
        }
    }
    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE ima[height][width];
    float averr = 0.0;
    float averg = 0.0;
    float averb = 0.0;
    int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float gxRed = 0.0;
            float gxGreen = 0.0;
            float gxBlue = 0.0;

            float gyRed = 0.0;
            float gyGreen = 0.0;
            float gyBlue = 0.0;

            // create group of 3x3
            for (int g = -1; g <= 1; g++)
            {
                for (int s = -1; s <= 1; s++)
                {
                    if (i + g >= 0 && i + g < height && j + s >= 0 && j + s < width)
                    {

                        gxRed += image[i + g][j + s].rgbtRed * Gx[g + 1][s + 1];
                        gxGreen += image[i + g][j + s].rgbtGreen * Gx[g + 1][s + 1];
                        gxBlue += image[i + g][j + s].rgbtBlue * Gx[g + 1][s + 1];

                        gyRed += image[i + g][j + s].rgbtRed * Gy[g + 1][s + 1];
                        gyGreen += image[i + g][j + s].rgbtGreen * Gy[g + 1][s + 1];
                        gyBlue += image[i + g][j + s].rgbtBlue * Gy[g + 1][s + 1];
                    }
                }
            }
            averr = round((sqrt((gxRed * gxRed) + (gyRed * gyRed))));
            averg = round((sqrt((gxGreen * gxGreen) + (gyGreen * gyGreen))));
            averb = round((sqrt((gxBlue * gxBlue) + (gyBlue * gyBlue))));

            if (averr > 255)
            {
                averr = 255;
            }
            if (averg > 255)
            {
                averg = 255;
            }
            if (averb > 255)
            {
                averb = 255;
            }

            ima[i][j].rgbtRed = averr;
            ima[i][j].rgbtGreen = averg;
            ima[i][j].rgbtBlue = averb;

            gxRed = 0.0;
            gxGreen = 0.0;
            gxBlue = 0.0;

            gyRed = 0.0;
            gyGreen = 0.0;
            gyBlue = 0.0;
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = ima[i][j];
        }
    }
}
