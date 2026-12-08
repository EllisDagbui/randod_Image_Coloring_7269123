
#include <iostream>
#include <fstream>
#include <ctime>
#include <vector>
#include <stdexcept>
#include <cstdlib>
#include <string>

using namespace std;

class colour {
private:
    double red, green, blue;

public:
    colour(double r = 0.0, double g = 0.0, double b = 0.0) {
        red = r;
        green = g;
        blue = b;
    }

    // Getters
    double getRed() {
        return red;
    }

    double getGreen() {
        return green;
    }

    double getBlue() {
        return blue;
    }

    // Setters
    void setRed(double v) {
        red = v;
    }

    void setGreen(double v) {
        green = v;
    }

    void setBlue(double v) {
        blue = v;
    }
};

class image {
private:
    int width, height;
    vector<colour> pixelArray;

public:
    image(int w, int h) {
        width = w;
        height = h;
        pixelArray = vector<colour>(pixelCount(w, h));
    }

    unsigned int pixelIndex(int x, int y) {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            throw out_of_range("coordinates outside the range");
        }

        return y * width + x;
    }

    unsigned int pixelCount(int width, int height) {
        if (width <= 0 || height <= 0) {
            throw invalid_argument("height or width must be positive");
        }

        return width * height;
    }

    int getWidth() {
        return width;
    }

    int getHeight() {
        return height;
    }

    colour& pixelLocation(int x, int y) {
        return pixelArray[pixelIndex(x, y)];
    }

    void createPPM(string fileName) {
        ofstream file(fileName);

        if (!file) {
            throw runtime_error("Could not create file");
        }

        file << "P3\n";
        file << width << " " << height << "\n";
        file << "255\n";

        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                colour& pixel = pixelLocation(x, y);

                file << pixel.getRed() << " " << pixel.getGreen() << " " << pixel.getBlue() << "\n";
            }
        }

        file.close();
    }
};

int main() {
    srand(time(0));

    image img1(1920, 1080);
    image img2(1920, 1080);
    image img3(1920, 1080);

    // img1
    int randondNum = rand() % 255;

    for (int i = 1; i < 1920; i = i + ((randondNum % 10) + 1)) {
        for (int b = 1; b < 600; b++) {
            img1.pixelLocation(i, b) = colour(randondNum, 0, 200);
            img1.pixelLocation(i, b) = colour(30, randondNum, 0);
            img1.pixelLocation(i, b) = colour(89, 0, randondNum);
        }
    }

    randondNum = rand() % 255;

    for (int i = 1; i < 1920; i = i + ((randondNum % 10) + 1)) {
        for (int b = 600; b < 1080; b++) {
            img1.pixelLocation(i, b) = colour(randondNum, 0, 200);
            img1.pixelLocation(i, b) = colour(30, randondNum, 0);
            img1.pixelLocation(i, b) = colour(randondNum, 255, randondNum);
        }
    }

    img1.createPPM("img1.ppm");

    // img2
    randondNum = rand() % 255;

    for (int i = 1; i < 1920; i = i + ((randondNum % 10) + 1)) {
        for (int b = 1; b < 600; b++) {
            img2.pixelLocation(i, b) = colour(randondNum, 0, 200);
            img2.pixelLocation(i, b) = colour(30, randondNum, 0);
            img2.pixelLocation(i, b) = colour(randondNum, 255, randondNum);
        }
    }

    for (int i = 1; i < 1920; i = i + ((randondNum % 10) + 1)) {
        for (int b = 600; b < 1080; b++) {
            img3.pixelLocation(i, b) = colour(randondNum, 0, 200);
            img3.pixelLocation(i, b) = colour(30, randondNum, 0);
            img3.pixelLocation(i, b) = colour(randondNum, 255, randondNum);
        }
    }

    img2.createPPM("img2.ppm");


    // img3
    randondNum = rand() % 255;

    for (int i = 1; i < 1920; i = i + ((randondNum % 10) + 1)) {
        for (int b = 1; b < 1080; b++) {
            img3.pixelLocation(i, b) = colour(randondNum, 0, 200);
            img3.pixelLocation(i, b) = colour(30, randondNum, 0);
            img3.pixelLocation(i, b) = colour(randondNum, 25, 69);
        }
    }

    for (int i = 1; i < 1920; i = i + ((randondNum % 10) + 1)) {
        for (int b = 1; b < 1080; b++) {
            img3.pixelLocation(i, b) = colour(randondNum, 0, 200);
            img3.pixelLocation(i, b) = colour(30, randondNum, 0);
            img3.pixelLocation(i, b) = colour(2, 70, randondNum);
        }
    }

    img3.createPPM("img3.ppm");

    cout << "created" << endl;

    return 0;
}
