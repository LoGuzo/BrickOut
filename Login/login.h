#ifndef LOGIN_H
#define LOGIN_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class login;
}
QT_END_NAMESPACE

class Login : public QWidget
{
    Q_OBJECT
public:
    explicit Login(QWidget *parent = nullptr);
    ~Login();

public slots:
    void clickedSignIn();
    void clickedSignUp();

private:
    Ui::login *ui;

signals:
    void successedSignIn();
};

#endif // LOGIN_H
