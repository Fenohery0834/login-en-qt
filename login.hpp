#ifndef LOGIN_HPP
#define LOGIN_HPP

#include <QMainWindow>

namespace Ui {
class login;
}

class login : public QMainWindow
{
    Q_OBJECT

public:
    explicit login(QWidget *parent = nullptr);
    ~login();

private slots:
    void on_buttonConnexion_clicked();
    void on_buttonRetour_clicked();
    void on_buttonAfficherPassword_clicked();

private:
    Ui::login *ui;
};

#endif // LOGIN_HPP
