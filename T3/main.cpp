#include <iostream>
#include <vector>
#include <cmath>
#include <limits>

using namespace std;

class Curve {
public:
    virtual double calculateY(double x) const = 0;
    virtual ~Curve() {}
};

class Line : public Curve {
private:
    double a;
    double b;
public:
    Line(double a_, double b_) : a(a_), b(b_) {}
    double calculateY(double x) const override {
        return a * x + b;
    }
};

class Ellipse : public Curve {
private:
    double a;
    double b;
public:
    Ellipse(double a_, double b_) : a(a_), b(b_) {}
    double calculateY(double x) const override {
        double value = 1.0 - (x * x) / (a * a);
        if (value < 0) {
            throw runtime_error("No real solution for this x.");
        }
        return b * sqrt(value);
    }
};

class Hyperbola : public Curve {
private:
    double a;
    double b;
public:
    Hyperbola(double a_, double b_) : a(a_), b(b_) {}
    double calculateY(double x) const override {
        double value = (x * x) / (a * a) - 1.0;
        if (value < 0) {
            throw runtime_error("No real solution for this x.");
        }
        return b * sqrt(value);
    }
};

double getDouble() {
    double value;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Try again: ";
    }
    return value;
}

double getPositiveDouble() {
    double value;
    while (true) {
        value = getDouble();
        if (value > 0)
            return value;
        cout << "Value must be positive. Try again: ";
    }
}

int main() {
    vector<Curve*> curves;
    int choice;

    do {
        cout << "\n=== MENU ===\n";
        cout << "1. Add Line\n";
        cout << "2. Add Ellipse\n";
        cout << "3. Add Hyperbola\n";
        cout << "4. Calculate y(x)\n";
        cout << "0. Exit\n";
        cout << "Choose option: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter coefficient a: ";
            double a = getDouble();
            cout << "Enter coefficient b: ";
            double b = getDouble();
            curves.push_back(new Line(a, b));
            cout << "Line added.\n";
        }
        else if (choice == 2) {
            cout << "Enter semi-major axis a: ";
            double a = getPositiveDouble();
            cout << "Enter semi-minor axis b: ";
            double b = getPositiveDouble();
            curves.push_back(new Ellipse(a, b));
            cout << "Ellipse added.\n";
        }
        else if (choice == 3) {
            cout << "Enter parameter a: ";
            double a = getPositiveDouble();
            cout << "Enter parameter b: ";
            double b = getPositiveDouble();
            curves.push_back(new Hyperbola(a, b));
            cout << "Hyperbola added.\n";
        }
        else if (choice == 4) {
            if (curves.empty()) {
                cout << "No curves available.\n";
            }
            else {
                cout << "Enter x value: ";
                double x = getDouble();
                for (size_t i = 0; i < curves.size(); i++) {
                    try {
                        double y = curves[i]->calculateY(x);
                        cout << "Curve " << i + 1 << " y = " << y << endl;
                    }
                    catch (exception& e) {
                        cout << "Curve " << i + 1 << ": " << e.what() << endl;
                    }
                }
            }
        }
        else if (choice == 0) {
            cout << "Exiting...\n";
        }
        else {
            cout << "Invalid option.\n";
        }

    } while (choice != 0);

    for (Curve* c : curves)
        delete c;

    return 0;
}