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

      for (int k = 0; k < 2; k++) {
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


