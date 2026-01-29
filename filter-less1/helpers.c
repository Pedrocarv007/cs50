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

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    int r = 0;
    int g = 0;
    int b = 0;
    float sepiar = 0.0;
    float sepiag = 0.0;
    float sepiab = 0.0;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            r = image[i][j].rgbtRed;
            g = image[i][j].rgbtGreen;
            b = image[i][j].rgbtBlue;

            sepiar = 0.393 * r + 0.769 * g + 0.189 * b;
            sepiag = 0.349 * r + 0.686 * g + 0.168 * b;
            sepiab = 0.272 * r + 0.534 * g + 0.131 * b;

            if (sepiar > 255)
            {
                sepiar = 255;
            }
            if (sepiag > 255)
            {
                sepiag = 255;
            }
            if (sepiab > 255)
            {
                sepiab = 255;
            }

            image[i][j].rgbtRed = round(sepiar);
            image[i][j].rgbtGreen = round(sepiag);
            image[i][j].rgbtBlue = round(sepiab);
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
