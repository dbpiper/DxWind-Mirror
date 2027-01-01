// Copyright (c) 2002 Andreas Jönsson, www.AngelCode.com

#ifndef IMAGE_H
#define IMAGE_H

// We only need a low-resolution image as the overlay 
// is stretched to fill the screen by the hardware
#define IMG_W 320
#define IMG_H 240

typedef unsigned char BYTE;

extern BYTE image[IMG_H*IMG_W];

void InitImage();
void UpdateImage();

#endif