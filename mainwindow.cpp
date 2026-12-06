#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(std::make_unique<Ui::MainWindow>())
{
    ui->setupUi(this);

    connect(ui->addButton, &QPushButton::clicked,
            this, [this] { evaluate(Operation::Add); });
    connect(ui->subtractButton, &QPushButton::clicked,
            this, [this] { evaluate(Operation::Subtract); });
    connect(ui->multiplyButton, &QPushButton::clicked,
            this, [this] { evaluate(Operation::Multiply); });
    connect(ui->divideButton, &QPushButton::clicked,
            this, [this] { evaluate(Operation::Divide); });
    connect(ui->clearButton, &QPushButton::clicked, this, &MainWindow::clearCalculator);

    ui->firstEdit->setFocus();
}

MainWindow::~MainWindow() = default;

void MainWindow::evaluate(Operation operation)
{
    const Calculation result = calculate(ui->firstEdit->text(), ui->secondEdit->text(), operation);
    ui->resultLabel->setText(result.value);
    ui->errorLabel->setText(result.error);
}

void MainWindow::clearCalculator()
{
    ui->firstEdit->clear();
    ui->secondEdit->clear();
    ui->resultLabel->clear();
    ui->errorLabel->clear();
    ui->firstEdit->setFocus();
}
