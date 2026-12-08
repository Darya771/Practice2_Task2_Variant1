#include "mainwindow.h"
#include "telemetry_record.h"

#include <QApplication>
#include <string_view>

int main(int argc, char **argv)
{
    if (argc == 2 && std::string_view(argv[1]) == "--demo") {
        TelemetryRecord record("Survey-01");
        for (double altitude : {100.0, 120.0, 140.0})
            record.add_altitude(altitude);
        record.set_parameter("speed", 12.5);
        record.set_parameter("battery", 84.0);
        record.set_parameter("temperature", 38.2);
        record.set_parameter("signal", 91.0);
        record.print_parameters();
        return 0;
    }

    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    return app.exec();
}
