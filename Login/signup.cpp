#include "signup.h"
#include "./ui_signup.h"
#include "../Manager/singletonmanager.h"
#include "../Manager/authmanager.h"
#include "../Manager/databasemanager.h"
#include <QMessageBox>

SignUp::SignUp(QWidget* parent)
    : ui(new Ui::signup)
    , canUseId(false)
    , canUseNick(false)
{
    ui->setupUi(this);
    setWindowTitle("Sign Up");
    connect(ui->btn_id, &QPushButton::clicked, this, &SignUp::chkId);
    connect(ui->btn_nick, &QPushButton::clicked, this, &SignUp::chkNickName);
    connect(ui->btn_signup, &QPushButton::clicked, this, &SignUp::clickedSignUp);
}

SignUp::~SignUp(){
    delete ui;
}

void SignUp::chkId(){
    QString email = ui->edit_id->text();

    if(email.isEmpty())
        return;

    QRegularExpression emailRegex(
        "^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Za-z]{2,}$"
        );

    QRegularExpressionMatch match = emailRegex.match(email);
    if (!match.hasMatch()) {
        QMessageBox::warning(this, "형식 오류", "이메일 형식이 올바르지 않습니다.");
        return;
    }

    SingletonManager<DatabaseManager>::instance().checkEmailAvailable(email, [this](bool canUse){
        if(canUse){
            QMessageBox::information(this, "알림", "사용 가능한 아이디입니다.");
            canUseId = true;
            ui->btn_id->setEnabled(false);
        }
        else{
            QMessageBox::warning(this, "중복 오류", "이미 있는 아이디입니다.");
            ui->edit_id->clear();
        }
    });
}

void SignUp::chkNickName(){
    QString nick = ui->edit_nick->text();

    if(nick.isEmpty())
        return;
    SingletonManager<DatabaseManager>::instance().checkNicknameAvailable(nick, [this](bool canUse){
        if(canUse){
            QMessageBox::information(this, "알림", "사용 가능한 닉네임입니다.");
            canUseNick = true;
            ui->btn_nick->setEnabled(false);
        }
        else{
            QMessageBox::warning(this, "중복 오류", "이미 있는 닉네임입니다.");
            ui->edit_nick->clear();
        }
    });

}

void SignUp::clickedSignUp(){
    if(!canUseId)
        return;
    if(!canUseNick)
        return;

    QString email = ui->edit_id->text();
    QString nickname = ui->edit_nick->text();
    QString pass = ui->edit_pass->text();
    SingletonManager<AuthManager>::instance().signup(email, pass, nickname, [this](QString token, QString uid){
        QMessageBox::information(this, "알림", "회원가입 성공!");
    },[this](QString err){
         QMessageBox::warning(this, "회원가입 오류", err);
    });
}
