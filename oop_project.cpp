#include <iostream>
using namespace std;
#include "Image_Class.h"

int grayscale() {

// input the image from the user
  string filename;
  cout << "Please enter the image you want to convert to gray: ";
  cin >> filename;

  Image image(filename);
// iterate through image pixels to apply filter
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
  cout << "Please enter the name of the new image after conversion and specify the extension (.jpg, .png, .....):";
  cin >> filename;
  image.saveImage(filename);

  return 0;
}

int flip() {
  string filename;
  cout << "Please enter the image you want to flip: ";
  cin >> filename;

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

  cout << "Please enter the name of the new image after conversion and specify the extension (.jpg, .png, .....):";
  cin >> filename;
  flipped_image.saveImage(filename);

  return 0;
}


int main() {
  flip();
}