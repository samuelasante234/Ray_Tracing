#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

class Vector3D {
private:
    double x_;
    double y_;
    double z_;

public:
    Vector3D(double x = 0.0, double y = 0.0, double z = 0.0)
        : x_(x), y_(y), z_(z) {}

    double getX() const { return x_; }
    double getY() const { return y_; }
    double getZ() const { return z_; }

    void setX(double val) { x_ = val; }
    void setY(double val) { y_ = val; }
    void setZ(double val) { z_ = val; }

    double magnitude() const {
        return std::sqrt(x_ * x_ + y_ * y_ + z_ * z_);
    }

    Vector3D normalized() const {
        double len = magnitude();
        if (len == 0.0) {
            throw std::runtime_error("Cannot normalize a zero-length vector.");
        }
        return Vector3D(x_ / len, y_ / len, z_ / len);
    }

    double dotProduct(const Vector3D& vector2) const {
        return x_ * vector2.x_ + y_ * vector2.y_ + z_ * vector2.z_;
    }

    Vector3D crossProduct(const Vector3D& vector2) const {
        return Vector3D(
            y_ * vector2.z_ - z_ * vector2.y_,
            z_ * vector2.x_ - x_ * vector2.z_,
            x_ * vector2.y_ - y_ * vector2.x_
        );
    }

    Vector3D operator+(const Vector3D& vector2) const {
        return Vector3D(x_ + vector2.x_, y_ + vector2.y_, z_ + vector2.z_);
    }

    Vector3D operator-(const Vector3D& vector2) const {
        return Vector3D(x_ - vector2.x_, y_ - vector2.y_, z_ - vector2.z_);
    }

    Vector3D operator*(double scalar) const {
        return Vector3D(x_ * scalar, y_ * scalar, z_ * scalar);
    }

    Vector3D operator/(double scalar) const {
        if (scalar == 0.0) {
            throw std::runtime_error("Division by zero.");
        }
        return Vector3D(x_ / scalar, y_ / scalar, z_ / scalar);
    }

    void display() const {
        std::cout << "(" << x_ << ", " << y_ << ", " << z_ << ")";
    }
};

struct Pixel {
    uint8_t r = 0;
    uint8_t g = 0;
    uint8_t b = 0;

    Pixel() = default;
    Pixel(uint8_t red, uint8_t green, uint8_t blue)
        : r(red), g(green), b(blue) {}
};

class Image {
private:
    int width_;
    int height_;
    std::vector<Pixel> data_;

    bool inBounds(int x, int y) const {
        return x >= 0 && x < width_ && y >= 0 && y < height_;
    }

public:
    Image(int width, int height) : width_(width), height_(height) {
        if (width <= 0 || height <= 0) {
            throw std::invalid_argument("Image dimensions must be positive.");
        }
        data_.resize(width_ * height_, Pixel(0, 0, 0));
    }

    int getWidth() const { return width_; }
    int getHeight() const { return height_; }

    void setPixel(int x, int y, const Pixel& color) {
        if (!inBounds(x, y)) {
            throw std::out_of_range("Coordinates out of image bounds.");
        }
        data_[y * width_ + x] = color;
    }

    Pixel getPixel(int x, int y) const {
        if (!inBounds(x, y)) {
            throw std::out_of_range("Coordinates out of image bounds.");
        }
        return data_[y * width_ + x];
    }

    void fill(const Pixel& color) {
        for (Pixel& p : data_) {
            p = color;
        }
    }

    void fillGradient(const Pixel& startColor, const Pixel& endColor) {
        double maxDist = static_cast<double>(width_ + height_ - 2);
        for (int y = 0; y < height_; ++y) {
            for (int x = 0; x < width_; ++x) {
                double t = (maxDist > 0.0) ? (x + y) / maxDist : 0.0;
                uint8_t r = static_cast<uint8_t>(startColor.r * (1.0 - t) + endColor.r * t);
                uint8_t g = static_cast<uint8_t>(startColor.g * (1.0 - t) + endColor.g * t);
                uint8_t b = static_cast<uint8_t>(startColor.b * (1.0 - t) + endColor.b * t);
                setPixel(x, y, Pixel(r, g, b));
            }
        }
    }

    void savePPM(const std::string& filename) const {
        std::ofstream out(filename);
        if (!out) {
            throw std::runtime_error("Failed to create file: " + filename);
        }

        out << "P3\n" << width_ << " " << height_ << "\n255\n";
        for (int y = 0; y < height_; ++y) {
            for (int x = 0; x < width_; ++x) {
                const Pixel& p = data_[y * width_ + x];
                out << static_cast<int>(p.r) << " "
                    << static_cast<int>(p.g) << " "
                    << static_cast<int>(p.b) << " ";
            }
            out << "\n";
        }
    }

    void displayInfo() const {
        std::cout << "Image (" << width_ << "x" << height_ << ")\n";
    }
};

Pixel randomColor(std::mt19937& rng) {
    std::uniform_int_distribution<int> dist(0, 255);
    return Pixel(
        static_cast<uint8_t>(dist(rng)),
        static_cast<uint8_t>(dist(rng)),
        static_cast<uint8_t>(dist(rng))
    );
}

int main() {
    try {
        std::random_device rd;
        std::mt19937 rng(rd());

        const int width = 256;
        const int height = 256;

        // Image 1: Random diagonal gradient
        Image img1(width, height);
        img1.fillGradient(randomColor(rng), randomColor(rng));
        img1.savePPM("image_1.ppm");
        std::cout << "Generated image_1.ppm - ";
        img1.displayInfo();

        // Image 2: Red diagonal gradient (dark crimson to bright red-orange)
        Image img2(width, height);
        img2.fillGradient(Pixel(120, 0, 20), Pixel(255, 90, 70));
        img2.savePPM("image_2.ppm");
        std::cout << "Generated image_2.ppm - ";
        img2.displayInfo();

        // Image 3: Blue diagonal gradient (deep navy to sky blue)
        Image img3(width, height);
        img3.fillGradient(Pixel(10, 30, 120), Pixel(70, 200, 255));
        img3.savePPM("image_3.ppm");
        std::cout << "Generated image_3.ppm -";
        img3.displayInfo();

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}