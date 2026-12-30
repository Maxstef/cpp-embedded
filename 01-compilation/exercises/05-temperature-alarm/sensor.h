#ifndef SENSOR_H
#define SENSOR_H

namespace sensor {
    void init();
    int readCelsius(bool verbose = false);
}

#endif // SENSOR_H