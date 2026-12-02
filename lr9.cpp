#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>

constexpr double kPi = 3.14159265358979323846;

struct Point {
    double x;
    double y;
};

class GeometricFigure {
public:
    virtual ~GeometricFigure() = default;

    void setCenter(double x, double y) {
        cx_ = x;
        cy_ = y;
    }
    double centerX() const { return cx_; }
    double centerY() const { return cy_; }
    double angle() const { return angle_; }
    double scale() const { return scale_; }
    bool isVisible() const { return visible_; }

    void setScale(double factor) {
        if (factor <= 0.0) {
            throw std::invalid_argument("Масштабний фактор має бути додатним");
        }
        scale_ = factor;
    }

    virtual void show() = 0;
    virtual void hide() = 0;
    virtual void rotate(double degrees) = 0;
    virtual void move(double dx, double dy) = 0;

protected:
    GeometricFigure(double cx, double cy, double scale)
        : cx_(cx), cy_(cy), angle_(0.0), scale_(scale), visible_(false) {
        if (scale <= 0.0) {
            throw std::invalid_argument("Масштабний фактор має бути додатним");
        }
    }

    static double normalize(double degrees) {
        double r = std::fmod(degrees, 360.0);
        return r < 0.0 ? r + 360.0 : r;
    }

    double cx_;
    double cy_;
    double angle_;
    double scale_;
    bool visible_;
};

class Triangle : public GeometricFigure {
public:
    Triangle(double cx, double cy, Point a, Point b, Point c, double scale = 1.0)
        : GeometricFigure(cx, cy, scale), base_{a, b, c} {}

    void show() override {
        visible_ = true;
        std::cout << "Показано трикутник з центром (" << cx_ << ", " << cy_ << ")\n";
        printVertices();
    }

    void hide() override {
        visible_ = false;
        std::cout << "Зображення трикутника знищено\n";
    }

    void rotate(double degrees) override {
        angle_ = normalize(angle_ + degrees);
        std::cout << "Трикутник повернуто на " << degrees << " градусів, поточний кут " << angle_ << "\n";
    }

    void move(double dx, double dy) override {
        cx_ += dx;
        cy_ += dy;
        std::cout << "Трикутник зсунуто на вектор (" << dx << ", " << dy << ")\n";
    }

    void printVertices() const {
        std::vector<Point> v = absoluteVertices();
        std::cout << "  вершини: ";
        for (const Point& p : v) {
            std::cout << "(" << p.x << ", " << p.y << ") ";
        }
        std::cout << "\n";
    }

private:
    std::vector<Point> absoluteVertices() const {
        const double rad = angle_ * kPi / 180.0;
        const double c = std::cos(rad);
        const double s = std::sin(rad);
        std::vector<Point> result;
        for (const Point& p : base_) {
            double x = p.x * scale_;
            double y = p.y * scale_;
            result.push_back(Point{cx_ + x * c - y * s, cy_ + x * s + y * c});
        }
        return result;
    }

    Point base_[3];
};

int main() {
    std::cout << "Лабораторна робота № 9, варіант 22 (варіант 2 з методички): абстрактна фігура і трикутник\n\n";

    try {
        GeometricFigure* figure = new Triangle(0.0, 0.0, Point{-1.0, 0.0}, Point{1.0, 0.0}, Point{0.0, 2.0}, 1.0);
        std::cout << "Початковий стан:\n";
        figure->show();

        std::cout << "\nОперації через вказівник на абстрактний клас:\n";
        figure->move(3.0, 2.0);
        figure->rotate(90.0);
        figure->setScale(2.0);
        figure->show();
        figure->hide();

        std::cout << "\nАтрибути: центр (" << figure->centerX() << ", " << figure->centerY()
                  << "), кут " << figure->angle() << ", масштаб " << figure->scale()
                  << ", видимий: " << (figure->isVisible() ? "так" : "ні") << "\n";

        delete figure;
    } catch (const std::exception& e) {
        std::cout << "Помилка: " << e.what() << "\n";
    }

    std::cout << "\nПеревірка винятків:\n";
    try {
        Triangle bad(0.0, 0.0, Point{0, 0}, Point{1, 0}, Point{0, 1}, -2.0);
        std::cout << "не очікувалося\n";
    } catch (const std::invalid_argument& e) {
        std::cout << "перехоплено: " << e.what() << "\n";
    }

    try {
        Triangle t(0.0, 0.0, Point{0, 0}, Point{1, 0}, Point{0, 1});
        t.setScale(0.0);
        std::cout << "не очікувалося\n";
    } catch (const std::invalid_argument& e) {
        std::cout << "перехоплено: " << e.what() << "\n";
    }

    std::cout << "\nАбстрактний клас не можна створити напряму, це перевіряється під час компіляції.\n";
    return 0;
}
