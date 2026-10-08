/*
 * CS213 - Assignment 1 - Part 2
 * Course: Object Oriented Programming, CS213
 * Section: S1 S2
 *
 * Team Members & IDs:
 *   - Ibrahim Ayman, 20250003
 *   - Taha Mohammed Hussein, 20250335
 *   - Kareem gamal, 20250484
 *   - Mohammed ibrahim, 20250532
 *
 * Work Breakdown:
 *   - 20250003: Filters 1, 5, ..., Menu
 *   - 20250335: Filters 2, 6, 10, 14
 *   - 20250484: Filters 3, 7, ...
 *   - 20250532: Filters 4, 8, ...
 *
 * Description:
 *   Console-based image processing application. Loads an image, applies a
 *   selected filter, and saves the result, using Image_Class.h.
 */

#include <iostream>
#include <cmath>
using namespace std;
#include "Image_Class.h"

int Resize(string filename) {
    Image image(filename);

    int resize_choice;

    cout << "Please choose the resize method: (1 for exact dimensions, 2 for ratio): ";

    cin >> resize_choice;

    int newWidth, newHeight;

    if (resize_choice == 1) {

        cout << "Please enter the new width and height of the image (for example: 800 600) : ";
        cin >> newWidth >> newHeight;

        if (newWidth <= 0 || newHeight <= 0) {
            cout << "Invalid dimensions, width and height must be greater than 0.\n";
            return 1;
        }
    }

    else if (resize_choice == 2) {

        double ratio;

        cout << "Please enter the resize ratio (for example: 0.5 for half size or 1.5 for 150%): ";
        cin >> ratio;

        if (ratio <= 0) {
            cout << "Invalid ratio! The ratio must be greater than 0.\n";
            return 1;
        }

        newWidth = static_cast<int>(round(image.width * ratio));
        newHeight = static_cast<int>(round(image.height * ratio));

        if (newWidth <= 0 || newHeight <= 0) {
            cout << "The ratio is too small and resulted in invalid dimensions.\n";
            return 1;
        }
    }

    else {

        cout << "Invalid choice!\n";
        return 1;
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

    cout << "Please enter the name of the new image after conversion and specify the extension (.jpg, .png, .....):\n";

    cin >> filename;

    resizedImage.saveImage(filename);

    return 0;
}

int Simple_Frame(string filename)
{
    Image image(filename);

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

    cout << "Enter the name of the new image after conversion and specify the extension (.jpg, .png, .....): ";
    cin >> filename;

    newImage.saveImage(filename);

    return 0;
}

void Double_Frame(Image &image, int thickness, int color[])
{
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

void Diamond_Frame(Image &image, int thickness, int color[])
{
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

int Decorative_Frame(string filename)
{
    Image image(filename);

    int choice;
    int thickness;
    int frame_color[3];
    int decoration_color[3];

    cout << "Please choose the decorative frame type (1 for double frame, 2 for diamond frame): ";
    cin >> choice;

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid choice!\n";
        return 1;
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

    cout << "Enter the name of the new image after conversion and specify the extension (.jpg, .png, .....): ";
    cin >> filename;

    newImage.saveImage(filename);

    return 0;
}

int Add_Frame_to_Image(string filename)
{
    int choice;

    cout << "Please choose the type of frame you want to add (1 for simple frame, 2 for decorative frame): ";
    cin >> choice;

    if (choice == 1)
    {
        Simple_Frame(filename);
    }
    else if (choice == 2)
    {
        Decorative_Frame(filename);
    }
    else
    {
        cout << "Invalid choice!\n";
        return 1;
    }

    return 0;
}

int grayscale(string filename) {

  Image image(filename);
  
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
  cout << "Please enter the name of the new image after conversion and specify the extension (.jpg, .png, .....):\n";
  cin >> filename;
  image.saveImage(filename);

  return 0;
}

int flip(string filename) {

  Image image(filename);
  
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
    return 1;
  }

  cout << "Please enter the name of the new image after conversion and specify the extension (.jpg, .png, .....):\n";
  cin >> filename;
  flipped_image.saveImage(filename);

  return 0;
}

int Darken_and_Lighten(string filename) {

  Image image(filename);

  int choice;
  cout << "Choose: \n1-Darken \n2-Lighten:\n";
  cin >> choice;

  Image new_image(image.width, image.height);

  if (cin.fail()) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid input!\n";
    return 1;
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
    return 1;
  }

  cout << "Please enter the name of the new image after conversion and specify the extension (.jpg, .png, .....):\n";
  cin >> filename;
  new_image.saveImage(filename);

  return 0;
}

int invert(string filename) {

  Image image(filename);

  Image inverted_image(image.width, image.height);

  for (int i = 0; i < image.width; ++i) {
    for (int j = 0; j < image.height; ++j) {
      for (int k = 0; k < image.channels; ++k) {
        inverted_image(i, j, k) = 255 - image(i, j, k);
      }
    }
  }

  cout << "Please enter the name of the new image after conversion and specify the extension (.jpg, .png, .....):\n";
  cin >> filename;
  inverted_image.saveImage(filename);

  return 0;
}

int BlacknWhite(string filename) {

  Image image(filename);

  for (int i = 0; i < image.width; i++) {
    for (int j = 0; j < image.height; j++) {
      int avg = (image(i, j, 0) + image(i, j, 1) + image(i, j, 2)) / 3;
      int value = (avg <= 127) ? 0 : 255;

      for (int k = 0; k < 3; k++)
        image(i, j, k) = value;
    }
  }

  cout << "Please enter the name of the new image after conversion and specify the extension (.jpg, .png, .....):\n";
  cin >> filename;
  image.saveImage(filename);

  return 0;
}

int rotate(string filename) {

  Image image(filename);
  int choice ;
    cout << "Choose: \n1-90 \n2-180 \n3-270\n";
    cin >> choice;
    if (cin.fail()) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Invalid input!\n";
      return 1;
    }
    else if (choice < 1 || choice > 3) {
      cout << "Invalid choice!\n" << endl;
      return 1;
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

  cout << "Please enter the name of the new image after conversion and specify the extension (.jpg, .png, .....):\n";
  cin >> filename;
  rotated_pic.saveImage(filename);

  return 0;
}





int edgeDetection(string filename) {

    Image image(filename);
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


            if (DiffSideways > 40 || DiffSideways < -40) {
                for (int k = 0; k < 3; k++) {
                    edgeDetected_pic(i,j,k) = 0;
                }
            }
            else if (DiffVerticly > 40 || DiffVerticly < -40) {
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

    cout << "Please enter the name of the new image after conversion and specify the extension (.jpg, .png, .....):\n";
    cin >> filename;
    edgeDetected_pic.saveImage(filename);
    return 0;
}



int OldTV(string filename) {
    Image image(filename);
    int H = image.height;
    int W = image.width;
    int spacing =2;
    if (spacing < H/100) {
        spacing = H/100;}

    for (int i = 0; i < W ; i++) {
        for (int j = 0; j < H ; j+= spacing) {
           for (int k = 0; k < 3; k++) {
               image(i,j,k) = image(i,j,k) * 0.7;

           }
        }
    }


    cout << "Please enter the name of the new image after conversion and specify the extension (.jpg, .png, .....):\n";
    cin >> filename;
    image.saveImage(filename);
}


int CropImages(string filename) {
    Image image(filename);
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

    cout << "Please enter the name of the new image after conversion and specify the extension (.jpg, .png, .....):\n";
    cin >> filename;
    CropedImage.saveImage(filename);
    return 0;
}

int purpleImage(string filename) {
    Image image(filename);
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

    cout << "Please enter the name of the new image after conversion and specify the extension (.jpg, .png, .....):\n";
    cin >> filename;
    image.saveImage(filename);
    return 0;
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

    cout << "Choose which filter you want to apply: \n 1-Gray Scale \n 2-Black & White \n 3-Invert \n 4-Frame \n 5-Flip \n 6-Rotate \n 7-Darken/Lighten \n 8-Resize \n 10-EdgeDetection \n 11-Crop Images \n 14-OldTV \n 15-purpleImage\n";
    cin >> choice;

    switch (choice) {
      case 1: grayscale(filename); break;
      case 2: BlacknWhite(filename); break;
      case 3: invert(filename); break; 
      case 4: Add_Frame_to_Image(filename); break;
      case 5: flip(filename); break; 
      case 6: rotate(filename); break;
      case 7: Darken_and_Lighten(filename); break;
      case 8: Resize(filename); break;
      case 10: edgeDetection(filename); break;
      case 11: CropImages(filename); break;
      case 14: OldTV(filename); break;
      case 15:purpleImage(filename); break;
      default: cout << "Invalid Selection\n"; break;
    }
  }

  return 0;
}
