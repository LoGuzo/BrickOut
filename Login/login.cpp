#include "login.h"
#include "./ui_login.h"
#include "../Login/signup.h"
#include "../Manager/singletonmanager.h"
#include "../Manager/databasemanager.h"
#include "../Manager/authmanager.h"
#include <QMessageBox>

Login::Login(QWidget *parent)
    : QWidget{parent}
    , ui(new Ui::login)
{
    ui->setupUi(this);

    connect(ui->btn_signin,&QPushButton::clicked,this,&Login::clickedSignIn);
    connect(ui->btn_signup,&QPushButton::clicked,this,&Login::clickedSignUp);
}

Login::~Login(){
    delete ui;
}

void Login::clickedSignIn(){
    QString email = ui->edit_id->text();
    QString pass = ui->edit_pass->text();

    SingletonManager<AuthManager>::instance().login(email, pass
    ,[=](QString idToken, QString uid){
        SingletonManager<DatabaseManager>::instance().fetchUserInfo(email);
        emit successedSignIn();
    },[this](QString err){
        QMessageBox::warning(this, "로그인 실패", err);
    });
}

void Login::clickedSignUp(){
    SignUp* signup = new SignUp(this);
    signup->exec();
}
