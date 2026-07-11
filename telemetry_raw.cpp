#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <optional>
#include <variant>
#include <string>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>

class Reading {
    public:
        float altitude;
        int batteryPercent;
        bool gpsFixOk;

        Reading(float alt, int battery, bool gpsOk) {
            altitude = alt;
            batteryPercent = battery;
            gpsFixOk = gpsOk;
        }

        void print() const {   // added const
            std::cout << "Altitude: " << altitude << "m | "
                       << "Battery: " << batteryPercent << "% | "
                       << "GPS Fix: " << (gpsFixOk ? "OK" : "NO FIX")
                       << std::endl;
        }
};

class Heartbeat {
    public:
        int sequenceNumber;
        Heartbeat(int seq) { sequenceNumber = seq; }
        void print() const { std::cout << "[HEARTBEAT] seq #" << sequenceNumber << std::endl; }   // added const
};

class GpsFixMessage {
    public:
        bool fixOk;
        GpsFixMessage(bool ok) { fixOk = ok; }
        void print() const { std::cout << "[GPS] Fix status: " << (fixOk ? "OK" : "LOST") << std::endl; }   // added const
};

class BatteryWarning {
    public:
        int percent;
        BatteryWarning(int pct) { percent = pct; }
        void print() const { std::cout << "[BATTERY WARNING] Level critical: " << percent << "%" << std::endl; }   // added const
};

using Message = std::variant<Heartbeat, GpsFixMessage, BatteryWarning>;

std::optional<Reading> generateNextReading(Reading previous) {
    if (rand() % 8 == 0) {
        return std::nullopt;
    }

    float altitudeChange = (rand() % 100 - 50) / 10.0f;
    float newAltitude = previous.altitude + altitudeChange;

    int newBattery = previous.batteryPercent - (rand() % 2);
    if (newBattery < 0) newBattery = 0;

    bool newGpsFix = (rand() % 20 != 0);

    return Reading(newAltitude, newBattery, newGpsFix);
}

Message classifyReading(Reading r, int seq) {
    if (r.batteryPercent <= 20) {
        return BatteryWarning(r.batteryPercent);
    } else if (!r.gpsFixOk) {
        return GpsFixMessage(false);
    } else {
        return Heartbeat(seq);
    }
}

void handleMessage(const Message &msg) {
    if (std::holds_alternative<Heartbeat>(msg)) {
        std::get<Heartbeat>(msg).print();
    } else if (std::holds_alternative<GpsFixMessage>(msg)) {
        std::get<GpsFixMessage>(msg).print();
    } else if (std::holds_alternative<BatteryWarning>(msg)) {
        std::get<BatteryWarning>(msg).print();
    }
}

class SensorSystem {
    private:
        std::thread workerThread;
        std::atomic<bool> running;
        std::mutex dataMutex;
        Reading latestReading;
        std::vector<Reading> history;
        int seqCounter;

        void run() {
            while (running) {
                Reading previous = getLatestReading();
                std::optional<Reading> result = generateNextReading(previous);

                if (result.has_value()) {
                    {
                        std::lock_guard<std::mutex> lock(dataMutex);
                        latestReading = result.value();
                        history.push_back(latestReading);
                    }
                    Message msg = classifyReading(result.value(), seqCounter++);
                    handleMessage(msg);
                } else {
                    std::cout << "[WARNING] No reading received this cycle - link dropout" << std::endl;
                }

                std::this_thread::sleep_for(std::chrono::milliseconds(500));
            }
        }

    public:
        SensorSystem() : running(true), latestReading(100.0f, 100, true), seqCounter(0) {
            history.push_back(latestReading);
            std::cout << "[SYSTEM] Sensor system starting..." << std::endl;
            workerThread = std::thread(&SensorSystem::run, this);
        }

        Reading getLatestReading() {
            std::lock_guard<std::mutex> lock(dataMutex);
            return latestReading;
        }

        ~SensorSystem() {
            running = false;

            if (workerThread.joinable()) {
                workerThread.join();
            }

            std::cout << "[SYSTEM] Sensor system shut down safely." << std::endl;
            std::cout << "\n--- Full History (" << history.size() << " readings) ---" << std::endl;
            for (size_t i = 0; i < history.size(); i++) {
                history[i].print();
            }
        }
};

int main() {
    srand(time(0));

    {
        SensorSystem sensor;

        for (int i = 0; i < 5; i++) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            Reading r = sensor.getLatestReading();
            std::cout << "[MAIN] Latest reading seen from main thread: ";
            r.print();
        }
    }

    std::cout << "[MAIN] Program ending." << std::endl;
    return 0;
}