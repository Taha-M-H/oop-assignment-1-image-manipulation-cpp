/*
 * CS213 - Assignment 1 - Part 2
 * Course: Object Oriented Programming, CS213
 * Section: S3 S4
 *
 * Team Members & IDs:
 *   - Ibrahim Ayman, 20250003
 *   - Taha Mohammed Hussein, 20250335
 *   - Kareem gamal, 20250484
 *   - Mohamed Ibrahim Mousa, 20250532
 *
 * Work Breakdown:
 *   - 20250003: Filters 1, 5, 9, 13, Menu
 *   - 20250335: Filters 2, 6, 10, 14
 *   - 20250484: Filters 3, 7, 11, 15
 *   - 20250532: Filters 4, 8, 12, 16, 17, 18
 *
 * Video link: [https://www.youtube.com/watch?v=3ObpzkpWGNo]
 * Doc link: [https://docs.google.com/document/d/1RKcej-zPl13sPfMlUNSjgGS-IdLiocB8V9fNzaj2Tf4/edit?usp=sharing]
 * Description:
 *   Console-based image processing application. Loads an image, applies a
 *   selected filter, and saves the result, using Image_Class.h.
 */

#include <iostream>
#include <cmath>
#include "Image_Class.h"

using namespace std;


Image Oil(const Image& image) {
    Image result(image.width, image.height);

    int radius = 4;
    const int levels = 20;

    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            int intensityCount[levels] = {0};
            int sumR[levels] = {0};
            int sumG[levels] = {0};
            int sumB[levels] = {0};

            for (int dx = -radius; dx <= radius; dx++) {
                for (int dy = -radius; dy <= radius; dy++) {
                    int ni = i + dx;
                    int nj = j + dy;

                    if (ni >= 0 && ni < image.width && nj >= 0 && nj < image.height) {
                        int r = image(ni, nj, 0);
                        int g = image(ni, nj, 1);
                        int b = image(ni, nj, 2);

                        int intensity = (int)(0.299 * r + 0.587 * g + 0.114 * b);
                        int curLevel = (intensity * levels) / 256;

                        if (curLevel >= levels) curLevel = levels - 1;

                        intensityCount[curLevel]++;
                        sumR[curLevel] += r;
                        sumG[curLevel] += g;
                        sumB[curLevel] += b;
                    }
                }
            }

            int maxIndex = 0;
            int maxCount = 0;
            for (int l = 0; l < levels; l++) {
                if (intensityCount[l] > maxCount) {
                    maxCount = intensityCount[l];
                    maxIndex = l;
                }
            }

            result(i, j, 0) = sumR[maxIndex] / maxCount;
            result(i, j, 1) = sumG[maxIndex] / maxCount;
            result(i, j, 2) = sumB[maxIndex] / maxCount;
        }
    }

    return result;
}

Image Skew(const Image& image) {
    
  int skew_choice;

    while (true) {
        cout << "Choose skew direction: (1 for horizontal, 2 for vertical): ";
  
        cin >> skew_choice;
        if (skew_choice != 1 && skew_choice != 2) {
            cout << "Invalid choice!\n";
            continue;
        }
        else {break;}
    }


    double skew_factor;


    while (true) {
    cout << "Enter skew factor (e.g., 0.5 for 50%): ";
    cin >> skew_factor;

    if (skew_factor < -1.0 || skew_factor > 1.0) {
        cout << "Invalid skew factor! It must be between -1.0 and 1.0.\n";
        continue;
    }
    else {break;}
    }

    int newWidth = image.width;
    int newHeight = image.height;

    int offsetX = 0;
    int offsetY = 0;

    if (skew_choice == 1) {
        int shift = static_cast<int>(image.height * abs(skew_factor));

        newWidth = image.width + shift;

        if (skew_factor < 0) {
            offsetX = shift;
        }
    }
    else {
        int shift = static_cast<int>(image.width * abs(skew_factor));

        newHeight = image.height + shift;

        if (skew_factor < 0) {
            offsetY = shift;
        }
    }

    Image skewedImage(newWidth, newHeight);

    for (int x = 0; x < image.width; x++) {
        for (int y = 0; y < image.height; y++) {

            int newX = x;
            int newY = y;

            if (skew_choice == 1) {
                newX = x + static_cast<int>(y * skew_factor) + offsetX;
            }
            else {
                newY = y + static_cast<int>(x * skew_factor) + offsetY;
            }

            if (newX >= 0 && newX < newWidth && newY >= 0 && newY < newHeight) {

                for (int k = 0; k < 3; k++) {
                    skewedImage(newX, newY, k) = image(x, y, k);
                }
            }
        }
    }
    return skewedImage;
}

void Infrared(Image& image) {

    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            int red = image(i, j, 0);
            int green = image(i, j, 1);
            int blue = image(i, j, 2);

            int brightness = static_cast<int>(0.299 * red + 0.587 * green + 0.114 * blue);

            image(i, j, 0) = 255;
            image(i, j, 1) = brightness;
            image(i, j, 2) = brightness;
        }
    }
}

void Blur(Image& image) {
    int kernelSize;
    cout << "Enter the size of the blur kernel (odd number): ";
    cin >> kernelSize;

    if (kernelSize % 2 == 0 || kernelSize < 1) {
        cout << "Invalid kernel size! It must be a positive odd number.\n";
        return;
    }

    Image blurredImage(image.width, image.height);

    int offset = kernelSize / 2;

    for (int x = 0; x < image.width; x++) {
        for (int y = 0; y < image.height; y++) {
            int sum[3] = {0, 0, 0};
            int count = 0;

            for (int i = -offset; i <= offset; i++) {
                for (int j = -offset; j <= offset; j++) {
                    int newX = x + i;
                    int newY = y + j;

                    if (newX >= 0 && newX < image.width && newY >= 0 && newY < image.height) {
                        for (int k = 0; k < 3; k++) {
                            sum[k] += image(newX, newY, k);
                        }
                        count++;
                    }
                }
            }

            for (int k = 0; k < 3; k++) {
                blurredImage(x, y, k) = sum[k] / count;
            }
        }
    }
    image = blurredImage;
}

Image Resize(const Image& image) {

    int resize_choice;

    cout << "Please choose the resize method: (1 for exact dimensions, 2 for ratio): ";

    cin >> resize_choice;

    int newWidth, newHeight;

    if (resize_choice == 1) {

        cout << "Please enter the new width and height of the image (for example: 800 600) : ";
        cin >> newWidth >> newHeight;

        if (newWidth <= 0 || newHeight <= 0) {
            cout << "Invalid dimensions, width and height must be greater than 0.\n";
            return image;
        }
    }

    else if (resize_choice == 2) {

        double ratio;

        cout << "Please enter the resize ratio (for example: 0.5 for half size or 1.5 for 150%): ";
        cin >> ratio;

        if (ratio <= 0) {
            cout << "Invalid ratio! The ratio must be greater than 0.\n";
            return image;
        }

        newWidth = static_cast<int>(round(image.width * ratio));
        newHeight = static_cast<int>(round(image.height * ratio));

        if (newWidth <= 0 || newHeight <= 0) {
            cout << "The ratio is too small and resulted in invalid dimensions.\n";
            return image;
        }
    }

    else {

        cout << "Invalid choice!\n";
        return image;
    }

    Image resizedImage(newWidth, newHeight);

    for (int newX = 0; newX < newWidth; newX++) {
        for (int newY = 0; newY < newHeight; newY++) {

            int originalX = (newX * image.width) / newWidth;
            int originalY = (newY * image.height) / newHeight;

            for (int k = 0; k < 3; k++) {
                resizedImage(newX, newY, k) = image(originalX, originalY, k);
            }
        }
    }
    return resizedImage;
}

Image Simple_Frame(const Image& image) {

    int thickness;
    int frame_color[3];

    cout << "Enter frame thickness: ";
    cin >> thickness;

    cout << "Enter frame RGB values: ";
    cin >> frame_color[0] >> frame_color[1] >> frame_color[2];

    int width = image.width;
    int height = image.height;

    int newWidth = width + 2 * thickness;
    int newHeight = height + 2 * thickness;

    Image newImage(newWidth, newHeight);

    for (int x = 0; x < width; x++)
    {
        for (int y = 0; y < height; y++)
        {
            for (int k = 0; k < 3; k++)
            {
                newImage(x + thickness, y + thickness, k) = image(x, y, k);
            }
        }
    }

    for (int x = 0; x < newWidth; x++)
    {
        for (int y = 0; y < newHeight; y++)
        {
            if (x < thickness || x >= width + thickness || y < thickness || y >= height + thickness)
            {
                for (int k = 0; k < 3; k++)
                {
                    newImage(x, y, k) = frame_color[k];
                }
            }
        }
    }
    return newImage;
}

void Double_Frame(Image &image, int thickness, int color[]) {
    int width = image.width;
    int height = image.height;

    int position = thickness / 6;

    for (int x = 0; x < width; x++)
    {
        for (int k = 0; k < 3; k++)
        {
            image(x, position, k) = color[k];
            image(x, height - position - 1, k) = color[k];
        }
    }

    for (int y = 0; y < height; y++)
    {
        for (int k = 0; k < 3; k++)
        {
            image(position, y, k) = color[k];
            image(width - position - 1, y, k) = color[k];
        }
    }
}

void Diamond_Frame(Image &image, int thickness, int color[]) {
    int width = image.width;
    int height = image.height;

    int size = thickness / 2;

    for (int x = 0; x < thickness; x++)
    {
        for (int y = 0; y < thickness; y++)
        {
            if (abs(x - size) + abs(y - size) <= size)
            {
                for (int k = 0; k < 3; k++)
                  {
                    image(x, y, k) = color[k];
                  }  
            }
        }
    }

    for (int x = width - thickness; x < width; x++)
    {
        for (int y = 0; y < thickness; y++)
        {
            if (abs(x - (width - size - 1)) + abs(y - size) <= size)
            {
                for (int k = 0; k < 3; k++)
                  {
                      image(x, y, k) = color[k];
                  } 
            }
        }
    }

    for (int x = 0; x < thickness; x++)
    {
        for (int y = height - thickness; y < height; y++)
        {
            if (abs(x - size) + abs(y - (height - size - 1)) <= size)
            {
                for (int k = 0; k < 3; k++)
                  {
                     image(x, y, k) = color[k];
                  }  
            }
        }
    }

    for (int x = width - thickness; x < width; x++)
    {
        for (int y = height - thickness; y < height; y++)
        {
            if (abs(x - (width - size - 1)) + abs(y - (height - size - 1)) <= size)
            {
                for (int k = 0; k < 3; k++)
                  {
                    image(x, y, k) = color[k];
                  }  
            }
        }
    }
}

Image Decorative_Frame(const Image& image) {
  
    int choice;
    int thickness;
    int frame_color[3];
    int decoration_color[3];

    cout << "Please choose the decorative frame type (1 for double frame, 2 for diamond frame): ";
    cin >> choice;

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid choice!\n";
        return image;
    }

    cout << "Enter frame thickness: ";
    cin >> thickness;

    cout << "Enter frame RGB values: ";
    cin >> frame_color[0] >> frame_color[1] >> frame_color[2];

    if (choice == 1)
    {
        cout << "Enter accent RGB values: ";
        cin >> decoration_color[0] >> decoration_color[1] >> decoration_color[2];
    }
    else
    {
        cout << "Enter diamond RGB values: ";
        cin >> decoration_color[0] >> decoration_color[1] >> decoration_color[2];
    }

    int width = image.width;
    int height = image.height;

    int newWidth = width + 2 * thickness;
    int newHeight = height + 2 * thickness;

    Image newImage(newWidth, newHeight);

    for (int x = 0; x < width; x++)
    {
        for (int y = 0; y < height; y++)
        {
            for (int k = 0; k < 3; k++)
            {
              newImage(x + thickness, y + thickness, k) = image(x, y, k);
            }
        }
    }

    for (int x = 0; x < newWidth; x++)
    {
        for (int y = 0; y < newHeight; y++)
        {
            if (x < thickness || x >= width + thickness || y < thickness || y >= height + thickness)
            {
                for (int k = 0; k < 3; k++)
                  {
                    newImage(x, y, k) = frame_color[k];
                  }  
            }
        }
    }

    if (choice == 1)
    {
        Double_Frame(newImage, thickness, decoration_color);
    }
    else
    {
        Diamond_Frame(newImage, thickness, decoration_color);
    }
    return newImage;
}

Image Add_Frame(const Image& image)
{
    int choice;

    cout << "Please choose the type of frame you want to add (1 for simple frame, 2 for decorative frame): ";
    cin >> choice;

    if (choice == 1)
    {
        return Simple_Frame(image);
    }
    else if (choice == 2)
    {
        return Decorative_Frame(image);
    }
    else
    {
        cout << "Invalid choice!\n";
        return image;
    }
}

void Grayscale(Image& image) {
  
  for (int i = 0; i < image.width; i++) {
    for (int j = 0; j < image.height; j++) {
      int avg = 0;
      for (int k = 0; k < 3; k++) {
        avg += image(i,j,k);
      }

      avg /= 3;

      image(i,j,0) = avg;
      image(i,j,1) = avg;
      image(i,j,2) = avg;
    }
  }
}

void Flip(Image& image) {

  int choice;
  cout << "Choose: \n1-Vertical FLip \n2-Horizontal Flip:\n";
  cin >> choice;

  Image flipped_image(image.width, image.height);

  if (choice == 1) {
    for(int i = 0; i < image.width; i++) {
      for(int j = 0; j < image.height; j++) {
        for(int k = 0; k < 3; k++) {
          flipped_image(i, j, k) = image(i, image.height - 1 - j, k);
        }
      }
    }
  }

  else if (choice == 2) {
    for(int i = 0; i < image.width; i++) {
      for(int j = 0; j < image.height; j++) {
        for(int k = 0; k < 3; k++) {
          flipped_image(i, j, k) = image(image.width - 1 - i, j, k);
        }
      }
    }
  }

  else {
    cout << "Invalid Choice!\n";
    return;
  }

  image = flipped_image;
}

void Darken_and_Lighten(Image& image) {

  int choice;
  cout << "Choose: \n1-Darken \n2-Lighten:\n";
  cin >> choice;

  Image new_image(image.width, image.height);

  if (cin.fail()) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid input!\n";
    return;
  }

  else if (choice == 1) {
    for (int i = 0; i < image.width; ++i) {
      for (int j = 0; j < image.height; ++j) {
        for (int k = 0; k < image.channels; ++k) {

          int temp = image(i, j, k) - (image(i, j, k) * 0.5);

          if (temp < 0) temp = 0;
          new_image(i, j, k) = temp;
        }
      }
    }
  }

  else if (choice == 2) {
    for (int i = 0; i < image.width; ++i) {
      for (int j = 0; j < image.height; ++j) {
        for (int k = 0; k < image.channels; ++k) {

          int temp = image(i, j, k) + (image(i, j, k) * 0.5);

          if (temp > 255) temp = 255;
          new_image(i, j, k) = temp;
        }
      }
    }
  }

  else {
    cout << "Invalid choice!\n" << endl;
    return;
  }
  image = new_image;
}

void Invert(Image& image) {

  Image inverted_image(image.width, image.height);

  for (int i = 0; i < image.width; ++i) {
    for (int j = 0; j < image.height; ++j) {
      for (int k = 0; k < image.channels; ++k) {
        inverted_image(i, j, k) = 255 - image(i, j, k);
      }
    }
  }
  image = inverted_image;
}

void Black_and_White(Image& image) {

  for (int i = 0; i < image.width; i++) {
    for (int j = 0; j < image.height; j++) {
      int avg = (image(i, j, 0) + image(i, j, 1) + image(i, j, 2)) / 3;
      int value = (avg <= 127) ? 0 : 255;

      for (int k = 0; k < 3; k++)
        image(i, j, k) = value;
    }
  }
}

Image Rotate(const Image& image) {

  int choice ;
    cout << "Choose: \n1-90 \n2-180 \n3-270\n";
    cin >> choice;
    if (cin.fail()) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Invalid input!\n";
      return image;
    }
    else if (choice < 1 || choice > 3) {
      cout << "Invalid choice!\n" << endl;
      return image;
    }


  int W = image.width;
  int H = image.height;
  Image rotated_pic((choice == 2) ? W : H, (choice == 2) ? H : W);

  for (int i = 0; i < W; i++) {
    for (int j = 0; j < H; j++) {
      for (int k = 0; k < 3; k++) {
        if (choice == 1)
          rotated_pic(H - (j + 1), i, k) = image(i, j, k);
        else if (choice == 2)
          rotated_pic(W - (i + 1), H - (j + 1), k) = image(i, j, k);
        else
          rotated_pic(j, W - (i + 1), k) = image(i, j, k);
      }
    }
  }
  return rotated_pic;
}

void Edge_Detection(Image& image) {

    int H = image.height;
    int W = image.width;
    for (int i = 0; i < W; i++) {
        for (int j = 0; j < H; j++) {
            int avg = 0;
            for (int k = 0; k < 3; k++) {
                avg += image(i,j,k);
            }

            avg /= 3;

            image(i,j,0) = avg;
            image(i,j,1) = avg;
            image(i,j,2) = avg;
        }
    }

    Image edgeDetected_pic(W , H);
    for (int i = 0; i < W -1; i++) {
        for (int j = 0; j < H -1; j++) {
            int DiffSideways = image(i,j,0) - image(i + 1,j,0);
            int DiffVerticly = image(i,j,0) - image(i,j + 1,0);


            if (DiffSideways > 35 || DiffSideways < -35) {
                for (int k = 0; k < 3; k++) {
                    edgeDetected_pic(i,j,k) = 0;
                }
            }
            else if (DiffVerticly > 35 || DiffVerticly < -35) {
                for (int k = 0; k < 3; k++) {
                    edgeDetected_pic(i,j,k) = 0;
                }
            }
            else  {
                for (int k = 0; k < 3; k++) {
                    edgeDetected_pic(i,j,k) = 255;
                }
            }

        }
    }
    image = edgeDetected_pic;
}

void Den_TV(Image& image) {
    int H = image.height;
    int W = image.width;

    for (int i = 0; i < W ; i++) {
        for (int j = 0; j < H -3 ; j += 4) {
            for (int k = 0; k < 3; k++) {
               image(i,j,k) *= 0.7;
               image(i,j + 1,k) *= 0.7;

               if (image(i,j + 2,k)> 196) {
                   image(i,j + 2,k)=255;}
               else{image(i,j + 2,k) *= 1.3;}

               if (image(i,j + 3,k)> 196) {
                   image(i,j + 3,k)=255;}
               else{image(i,j + 3,k) *= 1.3;}
             }
         }
     }
 }

Image Merge(const Image& img1, const Image& img2) {

  if (img1.width == img2.width && img1.height == img2.height) {
    Image result(img1.width, img1.height);

    for (int i = 0; i < img1.width; i++) {
      for (int j = 0; j < img1.height; j++) {
        for (int k = 0; k < 3; k++) {
          result(i,j,k) = (img1(i,j,k) + img2(i,j,k)) / 2;
        }
      }
    }
    return result;
  }

  int choice;
    cout << "Images have different dimensions!\n";
    cout << " 1- Resize to fit largest dimensions\n 2- Merge common area (crop to smallest dimensions)\n";
    cin >> choice;

  if (choice == 1) {
    int maxw = max(img1.width, img2.width);
    int maxh = max(img1.height,img2.height);
    
    Image result(maxw,maxh);

    for (int i = 0; i < maxw; i++) {
      for (int j = 0; j < maxh; j++) {
        int i1 = i * img1.width / maxw;
        int j1 = j * img1.height / maxh;

        int i2 = i * img2.width / maxw;
        int j2 = j * img2.height / maxh;

        for (int k = 0; k < 3; k++) {
          result(i,j,k) = (img1(i1,j1,k) + img2(i2,j2,k)) / 2;
        }
      }
    }
    return result;
  } 

  else if (choice == 2) {
    int minw = min(img1.width, img2.width);
    int minh = min(img1.height,img2.height);

    Image result(minw,minh);

    for (int i = 0; i < minw; i++) {
      for (int j = 0; j < minh; j++) {
        for (int k = 0; k < 3; k++) {
          result(i,j,k) = (img1(i,j,k) + img2(i,j,k)) / 2;
        }
      }
    }
    return result;
  }

  else {
    cout << "Invalid choice!\n" << endl;
    return img1;
  }
}

void Sunlight(Image& image) {
  Image result(image.width,image.height);

  for (int i = 0; i < image.width; i++) {
    for (int j = 0; j < image.height; j++) {
      
      result(i,j,0) = min(255, (int)(image(i,j,0) * 1.2));
      result(i,j,1) = min(255, (int)(image(i,j,1) * 1.15));
      result(i,j,2) = image(i,j,2);
    }
  }
    image = result;
}

Image Crop(const Image& image) {
    int x, y, w, h;
    bool isValid = false;

    while (!isValid) {
        cout << "enter the position that you want to crop from :(x / y)\n";
        cin >> x >> y;
        cout << "enter dimensions: (width / height)\n";
        cin >> w >> h;

        if (x < 0 || y < 0 || w <= 0 || h <= 0 || x + w > image.width || y + h > image.height) {
            cout << "Invalid input! Please enter dimensions inside the image bounds.\n\n";
        } else {
            isValid = true;
        }
    }

    Image CropedImage(w, h);
    for (int i = 0; i < w; i++) {
        for (int j = 0; j < h; j++) {
            for (int k = 0; k < 3; k++) {
                CropedImage(i, j, k) = image(i + x, j + y, k);
            }
        }
    }
    return CropedImage;
}

void Purple(Image& image) {

    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
          int tempR,tempG,tempB;

          tempR=image(i,j,0)*1.1;
          tempG=image(i,j,1)*0.8;
          tempB=image(i,j,2)*1.3;
          
          image(i,j,0)=min(tempR,255);
          image(i,j,1)=min(tempG,255);
          image(i,j,2)=min(tempB,255);
        }
    }
}

int main() {
  int choice;
  string filename; 
  cout << "Welcome to our image editor program\n";

  while (true) {
    cout << "Please enter the image you want to edit (ex: img.jpg or 0 to exit): \n";
    cin >> filename;

    if (filename == "0") {
      cout << "Exiting Program...\n";
      break;
    }

      try {
          Image image(filename);
      }
      catch (const std::invalid_argument&) {
          continue;
      }

    Image image(filename);

    cout << "Choose which filter you want to apply: \n0-Exit \n1-Gray Scale \n2-Black & White \n3-Invert \n4-Frame \n5-Flip \n6-Rotate"
                                                   " \n7-Darken/Lighten \n8-Resize \n9-Merge \n10-Edge Detection \n11-Crop \n12-Blur"
                                                   " \n13-Sunlight \n14-Den TV \n15-Purple \n16-Infrared \n17-Skew \n18-Oil Painting\n";
    cin >> choice;

    if  (choice == 0) {
      cout << "Exiting Program...\n";
      break;
    }

    switch (choice) {
      case 1: Grayscale(image); break;
      case 2: Black_and_White(image); break;
      case 3: Invert(image); break;
      case 4: image = Add_Frame(image); break;
      case 5: Flip(image); break;
      case 6: image = Rotate(image); break;
      case 7: Darken_and_Lighten(image); break;
      case 8: image = Resize(image); break;
      case 9: {
        string image2Filename;

        cout << "Enter the name of the second image to merge (ex: img2.jpg): \n";
        cin >> image2Filename;

        Image image2(image2Filename);
        
        image = Merge(image, image2);
         break;
      }
      case 10: Edge_Detection(image); break;
      case 11: image = Crop(image); break;
      case 12: Blur(image); break;
      case 13: Sunlight(image); break;
      case 14: Den_TV(image); break;
      case 15: Purple(image); break;
      case 16: Infrared(image); break;
      case 17: image = Skew(image); break;
      case 18: image = Oil(image); break;
      default: cout << "Invalid Selection\n"; continue;
    }

    string outputFilename;

    cout << "Filter applied successfully!\n";

      while (true) {
          cout << "Enter the name of the new image after conversion and specify the extension (.jpg, .png, .....):\n";
          cin >> outputFilename;
          try {
              image.saveImage(outputFilename);
              cout << "Image saved successfully!\n";
              break;}
          catch (const std::invalid_argument&) {
              continue;
          }
      }
  }
  return 0;
}
