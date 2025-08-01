#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include <QMainWindow>

namespace Ui {
class GameWindow;
}

class GameWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit GameWindow(QWidget *parent = nullptr);
    ~GameWindow();

private:
    Ui::GameWindow *ui;
    int cards[2][5];
    int cards_numb;
    int whichPres;

    void cards_gen();
    void get_data();
    void set_cards();
    void on_newCards_but_clicked();
    bool eventFilter(QObject *obj, QEvent *event) override;
};

#endif // GAMEWINDOW_H
