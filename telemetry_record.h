#pragma once

#include <map>
#include <string>
#include <vector>

class TelemetryRecord {
public:
    explicit TelemetryRecord(const std::string &name);
    void add_altitude(double altitude);
    void set_parameter(const std::string &name, double value);
    double average_altitude() const;
    double get_parameter(const std::string &name) const;
    void print_parameters() const;

private:
    std::string drone_name;
    std::vector<double> altitude_history;
    std::map<std::string, double> parameters;
};
