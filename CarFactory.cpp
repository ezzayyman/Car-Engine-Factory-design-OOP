#include <iostream>
using namespace std;


class Engine {
public:
    virtual void increase() = 0;
    virtual void decrease() = 0;
    virtual void setSpeed(int speed) = 0;
    virtual void info() = 0;
    virtual ~Engine() {}
};

class GasEngine : public Engine {
private:
    int speed = 0;
public:
    void increase() override { speed++; }
    void decrease() override { speed--; }
    void setSpeed(int s) override { speed = s; }

    void info() override {
        cout << "gas engine speed " << speed << endl;
    }
};


class ElectricEngine : public Engine {
private:
    int speed = 0;
public:
    void increase() override { speed++; }
    void decrease() override { speed--; }
    void setSpeed(int s) override { speed = s; }

    void info() override {
        cout << "electric engine speed " << speed << endl;
    }
};

class HybridEngine : public Engine {
private:
    GasEngine gas;
    ElectricEngine electric;
    int speed = 0;

public:
    void increase() override { speed++; }
    void decrease() override { speed--; }

    void setSpeed(int s) override {
        speed = s;

        if (speed < 50) {
            electric.setSpeed(speed);
        } else {
            gas.setSpeed(speed);
        }
    }

    void info() override {
        if (speed < 50) {
            cout << "hybrid > ELECTRIC speed " << speed << endl;
        } else {
            cout << "hybrid > GAS speed " << speed << endl;
        }
    }
};


class Car {
private:
    Engine* engine;
    int speed = 0;

public:
    Car(Engine* e) : engine(e) {}

    void setEngine(Engine* e) {
        engine = e;
    }

    void start() {
        speed = 0;
        engine->setSpeed(speed);
        cout << "3arabya goes vroom vroom\n";
    }

    void stop() {
        if (speed == 0) {
            cout << "3arabya no longer vroom vroom\n";
        } else {
            cout << "cant stop bcz speed not zero\n";
        }
    }

    void accelerate() {
        if (speed < 200) {
            speed += 20;
            engine->setSpeed(speed);
            cout << "accelerated to " << speed << endl;
            engine->info();
        }
    }

    void brake() {
        if (speed > 0) {
            speed -= 20;
            if (speed < 0) speed = 0;
            engine->setSpeed(speed);
            cout << "braked to " << speed << endl;
            engine->info();
        }
    }
};


class CarFactory {
public:
    static Engine* createEngine(string type) {
        if (type == "gas") return new GasEngine();
        if (type == "electric") return new ElectricEngine();
        if (type == "hybrid") return new HybridEngine();
        return nullptr;
    }

    static Car* createCar(string type) {
        Engine* e = createEngine(type);
        return new Car(e);
    }

    static void replaceEngine(Car* car, string type) {
        Engine* e = createEngine(type);
        car->setEngine(e);
    }
};


int main() {
    Car* car = CarFactory::createCar("hybrid");

    car->start();
    car->accelerate(); 
    car->accelerate(); 
    car->accelerate(); 

    car->brake();
    car->brake();

    cout << "\n--- Engine > Electric ---\n";
    CarFactory::replaceEngine(car, "electric");

    car->accelerate();
    car->accelerate();
    car->stop();
    car->brake();
    car->brake();
    car->brake();
    car->stop();


    return 0;
}
