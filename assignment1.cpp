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

    double dotProduct(const Vector3D& rhs) const {
        return x_ * rhs.x_ + y_ * rhs.y_ + z_ * rhs.z_;
    }

    Vector3D crossProduct(const Vector3D& rhs) const {
        return Vector3D(
            y_ * rhs.z_ - z_ * rhs.y_,
            z_ * rhs.x_ - x_ * rhs.z_,
            x_ * rhs.y_ - y_ * rhs.x_
        );
    }

    Vector3D operator+(const Vector3D& rhs) const {
        return Vector3D(x_ + rhs.x_, y_ + rhs.y_, z_ + rhs.z_);
    }

    Vector3D operator-(const Vector3D& rhs) const {
        return Vector3D(x_ - rhs.x_, y_ - rhs.y_, z_ - rhs.z_);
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

    void fillRandom(std::mt19937& rng) {
        std::uniform_int_distribution<int> channelDist(0, 255);
        for (Pixel& p : data_) {
            p.r = static_cast<uint8_t>(channelDist(rng));
            p.g = static_cast<uint8_t>(channelDist(rng));
            p.b = static_cast<uint8_t>(channelDist(rng));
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

int main() {
    try {
        std::random_device rd;
        std::mt19937 rng(rd());

        const int imageCount = 3;
        const int width = 64;
        const int height = 64;

        for (int i = 1; i <= imageCount; ++i) {
            Image img(width, height);
            img.fillRandom(rng);

            std::string filename = "random_image_" + std::to_string(i) + ".ppm";
            img.savePPM(filename);

            std::cout << "Generated " << filename << " -> ";
            img.displayInfo();
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}