#include "telemetry_record.h"

#include <cmath>
#include <iostream>
#include <numeric>
#include <stdexcept>

TelemetryRecord::TelemetryRecord(const std::string &name)
    : drone_name(name)
{
    if (name.find_first_not_of(" \t\r\n") == std::string::npos)
        throw std::invalid_argument("Drone name is empty");
}

void TelemetryRecord::add_altitude(double altitude)
{
    if (!std::isfinite(altitude) || altitude < 0)
        throw std::invalid_argument("Altitude must be finite and non-negative");
    altitude_history.push_back(altitude);
}

void TelemetryRecord::set_parameter(const std::string &name, double value)
{
    if (name.find_first_not_of(" \t\r\n") == std::string::npos || !std::isfinite(value))
        throw std::invalid_argument("Parameter name or value is invalid");
    if (name == "speed" && value < 0)
        throw std::invalid_argument("Speed must be non-negative");
    if ((name == "battery" || name == "signal") && (value < 0 || value > 100))
        throw std::invalid_argument("Battery and signal must be between 0 and 100");
    parameters.insert_or_assign(name, value);
}

double TelemetryRecord::average_altitude() const
{
    if (altitude_history.empty())
        return 0;
    // Суммируем высоты всех сохранённых измерений.
    const auto sum = std::accumulate(altitude_history.begin(), altitude_history.end(), 0.0L);
    return static_cast<double>(sum / altitude_history.size());
}

double TelemetryRecord::get_parameter(const std::string &name) const
{
    return parameters.at(name);
}

void TelemetryRecord::print_parameters() const
{
    std::cout << "Drone: " << drone_name << '\n'
              << "Average altitude: " << average_altitude() << " m\n";
    for (const auto &[name, value] : parameters)
        std::cout << name << ": " << value << '\n';
}
