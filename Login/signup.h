#ifndef SIGNUP_H
#define SIGNUP_H

#include <QDialog>


QT_BEGIN_NAMESPACE
namespace Ui {
class signup;
}
QT_END_NAMESPACE

class SignUp : public QDialog
{
    Q_OBJECT

public:
    explicit SignUp(QWidget* parent = nullptr);
    ~SignUp();

public slots:
    void                chkId();
    void                chkNickName();
    void                clickedSignUp();

private:
    Ui::signup          *ui;
    bool                canUseId;
    bool                canUseNick;
};

#endif // SIGNUP_H
