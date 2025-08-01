#include "mainwindow.h"
#include "gamewindow.h"
#include "./ui_mainwindow.h"
#include <QFile>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->name4->setVisible(0);
    ui->name5->setVisible(0);
    ui->name6->setVisible(0);
    ui->name1->move(80, 35);
    ui->name2->move(80, 70);
    ui->name3->move(80, 105);
    connect(ui->players_box, QOverload<int>::of(&QSpinBox::valueChanged), [this](int value) {
        bool ok;
        switch(ui->players_box->text().toInt(&ok)) {
        case 3:
            ui->name4->setVisible(0);
            ui->name1->move(80, 35);
            ui->name2->move(80, 70);
            ui->name3->move(80, 105);
            break;
        case 4:
            ui->name1->move(10, 35);
            ui->name2->move(10, 70);
            ui->name3->move(10, 105);
            ui->name4->setVisible(1);
            ui->name5->setVisible(0);
            break;
        case 5:
            ui->name5->setVisible(1);
            ui->name6->setVisible(0);
            break;
        case 6:
            ui->name6->setVisible(1);
            break;
        }
    });
    //connect(ui->start_button, &QPushButton::clicked, this, &MainWindow::on_start_button_clicked);

}


void MainWindow::on_start_button_clicked() {
    QFile file("data.txt");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Ошибка: не удалось создать файл!";
        return;
    }

    QTextStream out(&file);
    out << ui->cards_box->text() << "\n";
    out << ui->players_box->text() << "\n";
    out << ui->name1->text() << "\n";
    out << ui->name2->text() << "\n";
    out << ui->name3->text() << "\n";
    out << ui->name4->text() << "\n";
    out << ui->name5->text() << "\n";
    out << ui->name6->text() << "\n";
    file.close();

    w = new GameWindow(this);
    w->show();
}

MainWindow::~MainWindow()
{
    delete w;
    delete ui;
}
