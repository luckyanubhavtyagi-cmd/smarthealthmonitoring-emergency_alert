#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

// -------- Base Class --------
class Sensor {
protected:
    string name;

public:
    Sensor(string n) : name(n) {}
    virtual float readValue() = 0;
};

// -------- Sensors --------
class HeartSensor : public Sensor {
public:
    HeartSensor() : Sensor("Heart Rate") {}
    float readValue() override {
        return 60 + rand() % 80;
    }
};

class TempSensor : public Sensor {
public:
    TempSensor() : Sensor("Temperature") {}
    float readValue() override {
        return 35 + (rand() % 50) / 10.0;
    }
};

// -------- User --------
class User {
private:
    string name;
    int age;
    float height, weight;

public:
    void input() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;

        cout << "Enter Height (m): ";
        cin >> height;

        cout << "Enter Weight (kg): ";
        cin >> weight;
    }

    float getBMI() {
        return weight / (height * height);
    }

    void display() {
        cout << "\nUser: " << name << " | Age: " << age << endl;
        cout << "BMI: " << getBMI() << endl;
    }
};

// -------- Alert System --------
class AlertSystem {
private:
    int heartLimit = 100;
    float tempLimit = 38.0;

public:
    void analyze(float heart, float temp) {

        cout << "\n--- Health Analysis ---\n";

        if (heart > heartLimit || temp > tempLimit) {
            emergency(heart, temp);
        }
        else if (heart > 90 || temp > 37.5) {
            warning(heart, temp);
        }
        else {
            cout << "✅ Status: NORMAL\n";
        }
    }

    void warning(float heart, float temp) {
        cout << "⚠ WARNING: Slight abnormal condition!\n";
        cout << "Heart: " << heart << " Temp: " << temp << endl;
    }

    void emergency(float heart, float temp) {
        cout << "\n🚨 EMERGENCY ALERT 🚨\n";
        cout << "Critical Condition Detected!\n";
        cout << "Heart: " << heart << " Temp: " << temp << endl;

        Beep(1500, 700);

        cout << "📩 Sending emergency message...\n";
        cout << "📍 Sharing location...\n";
        cout << "🚑 Contacting hospital...\n\n";
    }
};

// -------- Logger --------
class Logger {
public:
    void save(float heart, float temp, float bmi) {
        ofstream file("health_log.txt", ios::app);
        file << "Heart: " << heart
             << " Temp: " << temp
             << " BMI: " << bmi << endl;
        file.close();
    }
};

// -------- Main System --------
class HealthSystem {
private:
    HeartSensor heart;
    TempSensor temp;
    AlertSystem alert;
    Logger logger;
    User user;

public:
    void menu() {
        cout << "\n====== SMART HEALTH SYSTEM ======\n";
        cout << "1. Enter User Details\n";
        cout << "2. Manual Health Input\n";
        cout << "3. Auto Monitoring\n";
        cout << "4. Save Data\n";
        cout << "5. Exit\n";
    }

    void run() {
        int choice;
        float heartVal = 0, tempVal = 0;

        do {
            menu();
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {

            case 1:
                user.input();
                user.display();
                break;

            case 2:
                cout << "Enter Heart Rate: ";
                cin >> heartVal;

                cout << "Enter Temperature: ";
                cin >> tempVal;

                alert.analyze(heartVal, tempVal);
                break;

            case 3: {
                int stopChoice;
                cout << "\nAuto Monitoring Started...\n";

                do {
                    heartVal = heart.readValue();
                    tempVal = temp.readValue();

                    cout << "\nHeart: " << heartVal
                         << " Temp: " << tempVal << endl;

                    alert.analyze(heartVal, tempVal);

                    if (heartVal > 120 || tempVal > 39) {
                        cout << "🚨 System stopped due to critical emergency!\n";
                        break;
                    }

                    cout << "\nPress 1 to continue, 0 to stop: ";
                    cin >> stopChoice;

                    Sleep(2000);

                } while (stopChoice != 0);

                cout << "Monitoring stopped.\n";
                break;
            }

            case 4:
                logger.save(heartVal, tempVal, user.getBMI());
                cout << "Data saved!\n";
                break;

            case 5:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
            }

        } while (choice != 5);
    }
};

// -------- Main --------
int main() {
    srand(time(0));

    HealthSystem system;
    system.run();

    return 0;
}