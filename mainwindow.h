#pragma once

#include <QMainWindow>
#include <memory>

#include "arithmetic.h"

namespace Ui { class MainWindow; }

class MainWindow final : public QMainWindow {
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    void evaluate(Operation operation);
    void clearCalculator();

    std::unique_ptr<Ui::MainWindow> ui;
};
