#pragma once

#include "telemetry_record.h"

#include <QWidget>
#include <optional>

class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QTableWidget;

class MainWindow : public QWidget {
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    void add_record();
    void clear_history();
    void update_summary();

    std::optional<TelemetryRecord> record;
    QLineEdit *name_input;
    QDoubleSpinBox *altitude_input;
    QDoubleSpinBox *speed_input;
    QDoubleSpinBox *battery_input;
    QDoubleSpinBox *temperature_input;
    QDoubleSpinBox *signal_input;
    QLabel *summary;
    QLabel *feedback;
    QTableWidget *table;
};
