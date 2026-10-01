/*
 * CS213 - Assignment 1 - Part 1
 * Course: Object Oriented Programming, CS213
 * Section: S31 S32
 *
 * Team Members & IDs:
 *   - Ibrahim Aymen, 20250003
 *   - Taha Mohammed Hussein, 20250335
 *   - Kareem gamal, 20250484
 *   - Mohammed ibrahim, 20250532
 *
 * Work Breakdown:
 *   - 20250003: Filters 1, 5, ..., Menu
 *   - 20250335: Filters 2, 6, ...
 *   - 20250484: Filters 3, 7, ...
 *   - 20250532: Filters 4, 8, ...
 *
 * Description:
 *   Console-based image processing application. Loads an image, applies a
 *   selected filter, and saves the result, using Image_Class.h.
 */

#include <iostream>
using namespace std;
#include "Image_Class.h"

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
          // Darken the pixel value by reducing it by 50%
          int temp = image(i, j, k) - (image(i, j, k) * 0.5);
          // Clamp the value to 0 if it goes below that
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
          // Increase the pixel value by 50% and clamp it to 255 if it exceeds that value
          int temp = image(i, j, k) + (image(i, j, k) * 0.5);
          // Clamp the value to 255 if it goes above that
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

int main() {
  cout << "Welcome to our image editor program\n";

  while (true) {
    cout << "Please enter the image you want to edit (or 0 to exit): \n";
    string filename; cin >> filename;

    if (filename == "0") {
      cout << "Exiting Program...\n";
      break;
    }

    cout << "Choose which filter you want to apply: \n1-Gray Scale \n2-Black & White \n3-Invert \n4-Frame \n5-Flip \n6-Rotate \n7-Darken/Lighten \n8-Resize:\n";
    int choice; cin >> choice;

    switch (choice) {
      case 1: grayscale(filename); break;
      case 2: BlacknWhite(filename); break;
      case 3: invert(filename); break; 
      case 5: flip(filename); break; 
      case 6: rotate(filename); break;
      case 7: Darken_and_Lighten(filename); break;
      default: cout << "Invalid Selection\n"; break;
    }
  }

  return 0;
}
