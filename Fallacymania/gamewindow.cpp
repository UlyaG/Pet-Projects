#include "gamewindow.h"
#include "ui_gamewindow.h"
#include <QRandomGenerator>
#include <QFile>
#include <QKeyEvent>

GameWindow::GameWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::GameWindow)
{
    ui->setupUi(this);
    get_data();
    cards_gen();
    set_cards();
    connect(ui->newCards_but, &QPushButton::clicked, this, &GameWindow::on_newCards_but_clicked);
    qApp->installEventFilter(this);
}

bool isHere(int value, int array[2][5]){
    for (int k=0; k<2; k++)
        for (int j=0; j<5; j++) {
            if (value == array[k][j])
                return 1;
            }
    return 0;
}

bool GameWindow::eventFilter(QObject *obj, QEvent *event) {
    if (event->type() == QEvent::KeyPress) {
        QKeyEvent *keyEvent = static_cast<QKeyEvent*>(event);

        if (cards_numb>2) {
            if ((keyEvent->key() == Qt::Key_S)||(keyEvent->key() == Qt::Key_D)) {
                //для первой карточки
                int pres = whichPres / 1000 + 1;
                qDebug() << "пришло" << whichPres << pres;
                if ((pres > cards_numb) || (cards[0][pres-1]==0)) {
                    whichPres -= pres*1000-2000;
                    qDebug() <<"перебор первого"<< whichPres << pres;
                    pres = 1;
                } else {
                    whichPres +=1000;
                    qDebug() <<"норм первого"<< whichPres << pres;
                }
                QString line = ":/cards/"+QString::number(cards[0][pres-1])+".png";
                QPixmap pixmap(line);
                ui->card11->setPixmap(pixmap);

                //для второй карточки
                pres = whichPres / 100 - whichPres / 1000 * 10 + 1;
                if ((pres > cards_numb) || (cards[0][pres-1]==0)) {
                    whichPres -= pres*100-200;
                    qDebug() <<"перебор второго"<< whichPres << pres;
                    pres = 1;
                } else {
                    whichPres +=100;
                    qDebug() <<"норм второго"<< whichPres << pres;
                }
                line = ":/cards/"+QString::number(cards[0][pres-1])+".png";
                pixmap.load(line);
                ui->card12->setPixmap(pixmap);
                return true;
            }
            if ((keyEvent->key() == Qt::Key_Down)||(keyEvent->key() == Qt::Key_Right)) {
                //для первой карточки
                int pres = whichPres / 10 - whichPres / 100 * 10 + 1;
                qDebug() << "пришло" << whichPres << pres;
                if ((pres > cards_numb) || (cards[1][pres-1]==0)) {
                    whichPres -= pres*10-20;
                    qDebug() <<"перебор первого"<< whichPres << pres;
                    pres = 1;
                } else {
                    whichPres +=10;
                    qDebug() <<"норм первого"<< whichPres << pres;
                }
                QString line = ":/cards/"+QString::number(cards[1][pres-1])+".png";
                QPixmap pixmap(line);
                ui->card21->setPixmap(pixmap);

                //для второй карточки

                pres = whichPres % 10 + 1;
                if ((pres > cards_numb) || (cards[1][pres-1]==0)) {
                    whichPres -= pres-2;
                    qDebug() <<"перебор второго"<< whichPres << pres;
                    pres = 1;
                } else {
                    whichPres +=1;
                    qDebug() <<"норм второго"<< whichPres << pres;
                }
                line = ":/cards/"+QString::number(cards[1][pres-1])+".png";
                pixmap.load(line);
                ui->card22->setPixmap(pixmap);
                return true;
            }
        }

    }
    return QWidget::eventFilter(obj, event);
}

void GameWindow::cards_gen() {
    for (int i=0; i<2; i++)
        for (int j=0; j<5; j++) {
            cards[i][j]=0;
        }
    for (int i=0;i<2;i++){
        for (int j=0; j<cards_numb; j++) {
            int card = QRandomGenerator::global()->bounded(44)+1;
            while (isHere(card, cards)) {
                card = QRandomGenerator::global()->bounded(44)+1;
            }
            cards[i][j]=card;
        }
    }
}

void GameWindow::on_newCards_but_clicked() {
    cards_gen();
    set_cards();
}

void GameWindow::set_cards(){
    QString line = ":/cards/"+QString::number(cards[0][0])+".png";
    QPixmap pixmap(line);
    ui->card11->setPixmap(pixmap);
    qDebug() << line;

    line = ":/cards/"+QString::number(cards[1][0])+".png";
    pixmap.load(line);
    ui->card21->setPixmap(pixmap);
    qDebug() << line;
    qDebug() << cards_numb;
    if (cards_numb==1) {
        ui->card12->setVisible(0);
        ui->card22->setVisible(0);
        ui->card11->move(110,140);
        ui->card21->move(770,140);
        whichPres = 1010;
    }
    else {
        line = ":/cards/"+QString::number(cards[0][1])+".png";
        pixmap.load(line);
        ui->card12->setPixmap(pixmap);
        line = ":/cards/"+QString::number(cards[1][1])+".png";
        pixmap.load(line);
        ui->card22->setPixmap(pixmap);
        whichPres = 1212;
    }
}

void GameWindow::get_data() {
    QFile file("data.txt");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Ошибка открытия файла:" << file.errorString();
        return;
    }

    QTextStream in(&file);
    bool ok;
    //кол-во карт
    QString line = in.readLine();
    cards_numb = line.toInt(&ok);

    //кол-во игроков
    line = in.readLine();
    int players = line.toInt(&ok);

    //имена игроков
    line = in.readLine();
    ui->label_11->setText(line);
    line = in.readLine();
    ui->label_12->setText(line);
    line = in.readLine();
    ui->label_13->setText(line);
    if (players>=4) {
        line = in.readLine();
        ui->label_14->setText(line);
        if (players>=5) {
            line = in.readLine();
            ui->label_15->setText(line);
            if (players==6){
                line = in.readLine();
                ui->label_16->setText(line);
            }
            else {
                ui->groupBox->resize(ui->groupBox->width(), 191);
                ui->spinBox_6->setVisible(0);
            }
        }
        else {
            ui->groupBox->resize(ui->groupBox->width(), 161);
            ui->spinBox_5->setVisible(0);
        }
    }
    else {
        ui->groupBox->resize(ui->groupBox->width(), 131);
        ui->spinBox_4->setVisible(0);
    }

    file.close();
}

GameWindow::~GameWindow()
{
    delete ui;
}
