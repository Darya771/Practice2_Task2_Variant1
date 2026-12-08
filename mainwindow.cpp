#include "mainwindow.h"

#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent) : QWidget(parent)
{
    setWindowTitle(tr("Практика № 2 · Задание 2 · Вариант 1"));
    resize(920, 420);
    auto *root = new QHBoxLayout(this);
    root->setContentsMargins(16, 16, 16, 16);
    root->setSpacing(16);

    auto *panel = new QGroupBox(tr("Новая запись"));
    auto *inputs = new QFormLayout(panel);
    name_input = new QLineEdit(QStringLiteral("Survey-01"), panel);
    name_input->setObjectName(QStringLiteral("droneName"));
    name_input->setMaxLength(64);
    inputs->addRow(tr("Имя БПЛА"), name_input);

    const auto add_number = [panel, inputs](const QString &label, const QString &id,
                                           double minimum, double maximum, double initial) {
        auto *field = new QDoubleSpinBox(panel);
        field->setObjectName(id);
        field->setRange(minimum, maximum);
        field->setDecimals(2);
        field->setKeyboardTracking(false);
        field->setValue(initial);
        inputs->addRow(label, field);
        return field;
    };
    altitude_input = add_number(tr("Высота, м"), QStringLiteral("altitude"), 0, 100000, 100);
    speed_input = add_number(tr("Скорость, м/с"), QStringLiteral("speed"), 0, 10000, 12.5);
    battery_input = add_number(tr("Заряд, %"), QStringLiteral("battery"), 0, 100, 84);
    temperature_input = add_number(tr("Температура, °C"), QStringLiteral("temperature"), -273.15, 1000, 38.2);
    signal_input = add_number(tr("Сигнал, %"), QStringLiteral("signal"), 0, 100, 91);

    auto *add = new QPushButton(tr("Добавить запись"), panel);
    add->setObjectName(QStringLiteral("addRecord"));
    inputs->addRow(add);
    feedback = new QLabel(panel);
    feedback->setObjectName(QStringLiteral("feedback"));
    feedback->setWordWrap(true);
    feedback->setMinimumHeight(40);
    inputs->addRow(feedback);
    root->addWidget(panel, 0, Qt::AlignTop);

    auto *right = new QVBoxLayout;
    root->addLayout(right, 1);
    summary = new QLabel(this);
    summary->setObjectName(QStringLiteral("summary"));
    summary->setStyleSheet(QStringLiteral("padding: 10px; background: #e9f2fa; color: #20374f;"));
    summary->setTextFormat(Qt::PlainText);
    summary->setWordWrap(true);
    right->addWidget(summary);

    table = new QTableWidget(0, 5, this);
    table->setObjectName(QStringLiteral("history"));
    table->setMinimumWidth(520);
    table->setHorizontalHeaderLabels({tr("Высота, м"), tr("Скорость, м/с"), tr("Заряд, %"),
                                      tr("Температура, °C"), tr("Сигнал, %")});
    auto *header = table->horizontalHeader();
    header->setSectionResizeMode(QHeaderView::ResizeToContents);
    header->setStretchLastSection(true);
    table->setAlternatingRowColors(true);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    right->addWidget(table, 1);

    auto *clear = new QPushButton(tr("Очистить историю"), this);
    clear->setObjectName(QStringLiteral("clearHistory"));
    right->addWidget(clear, 0, Qt::AlignRight);
    connect(add, &QPushButton::clicked, this, &MainWindow::add_record);
    connect(clear, &QPushButton::clicked, this, &MainWindow::clear_history);
    update_summary();
}

void MainWindow::add_record()
{
    const QString name = name_input->text().trimmed();
    if (name.isEmpty()) {
        feedback->setText(tr("Введите имя БПЛА."));
        name_input->setFocus();
        return;
    }

    if (!record) {
        record.emplace(name.toStdString());
        name_input->setText(name);
        name_input->setReadOnly(true);
    }

    record->add_altitude(altitude_input->value());
    record->set_parameter("speed", speed_input->value());
    record->set_parameter("battery", battery_input->value());
    record->set_parameter("temperature", temperature_input->value());
    record->set_parameter("signal", signal_input->value());

    const QLocale number_locale = locale();
    const double values[] = {altitude_input->value(), record->get_parameter("speed"),
                             record->get_parameter("battery"), record->get_parameter("temperature"),
                             record->get_parameter("signal")};
    const int row = table->rowCount();
    table->insertRow(row);
    for (int column = 0; column < table->columnCount(); ++column) {
        auto *cell = new QTableWidgetItem(number_locale.toString(values[column], 'f', 2));
        cell->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        table->setItem(row, column, cell);
    }

    table->scrollToBottom();
    feedback->setText(tr("Запись добавлена."));
    update_summary();
}

void MainWindow::clear_history()
{
    record.reset();
    table->setRowCount(0);
    name_input->setReadOnly(false);
    feedback->setText(tr("История очищена."));
    update_summary();
}

void MainWindow::update_summary()
{
    if (!record) {
        summary->setText(tr("История пуста · средняя высота 0 м"));
        return;
    }

    summary->setText(tr("%1 · записей %2 · средняя высота %3 м")
                         .arg(name_input->text(), QString::number(table->rowCount()),
                              locale().toString(record->average_altitude(), 'f', 2)));
}
