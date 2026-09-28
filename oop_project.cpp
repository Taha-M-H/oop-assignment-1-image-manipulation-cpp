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
int Darken_and_Lighten() {
  string filename;
  cout << "Please enter the image you want to Darken or Lighten: ";
  cin >> filename;

  Image image(filename);

  int choice;
  cout << "Choose: \n1-Darken \n2-Lighten:\n";
  cin >> choice;

  Image new_image(image.width, image.height);

  if (choice == 1) {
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
    cout << "Invalid choice!" << endl;
    return 1;
  }

  cout << "Please enter the name of the new image after conversion and specify the extension (.jpg, .png, .....):";
  cin >> filename;
  new_image.saveImage(filename);

  return 0;
}
int invert() {
  string filename;
  cout << "Please enter the image you want to invert: ";
  cin >> filename;

  Image image(filename);

  Image inverted_image(image.width, image.height);

  for (int i = 0; i < image.width; ++i) {
    for (int j = 0; j < image.height; ++j) {
      for (int k = 0; k < image.channels; ++k) {
        inverted_image(i, j, k) = 255 - image(i, j, k);
      }
    }
  }

  cout << "Please enter the name of the new image after conversion and specify the extension (.jpg, .png, .....):";
  cin >> filename;
  inverted_image.saveImage(filename);

  return 0;
}



Image BlacknWhite(Image pic) {
	for (int i = 0; i < pic.width; i++) {
		for (int j = 0; j < pic.height;j++) {

			int pexelAvg = (pic(i,j,0) + pic(i, j, 1) + pic(i, j, 2)) / 3;

			if (pexelAvg <= 127) {
				pic(i, j, 0) = 0;
				pic(i, j, 1) = 0;
				pic(i, j, 2) = 0;
			}
			else {

				pic(i, j, 0) = 255;
				pic(i, j, 1) = 255;
				pic(i, j, 2) = 255;

			}

		}
	}
	return pic;
}


int main() {

  return 0;

}