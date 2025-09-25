#include "startwidget.h"
#include "./ui_start.h"
#include "../Manager/authmanager.h"
#include "../Manager/databasemanager.h"
#include "../Manager/soundmanager.h"
#include "../Manager/singletonmanager.h"

StartWidget::StartWidget(QWidget *parent)
    : QWidget{parent}
    , ui(new Ui::Start)
    , originalBgm(0.f)
    , toggleBgm(true)
    , originalEffect(0.f)
    , toggleEffect(true)
{
    ui->setupUi(this);

    ui->volume_group->hide();

    connect(ui->StartButton, &QPushButton::clicked, this, [=](){
        emit startClicked();
    });
    connect(ui->btn_ranking, &QPushButton::clicked, this, [=](){
        emit rankingClicked();
    });
    connect(ui->SettingButton, &QPushButton::clicked, this, &StartWidget::toggleVolume);
    connect(ui->ok_button, &QPushButton::clicked, this, &StartWidget::exitSetting);
    connect(ui->bgm_button, &QPushButton::clicked, this, &StartWidget::muteBgm);
    connect(ui->effect_button, &QPushButton::clicked, this, &StartWidget::muteEffect);
    connect(ui->bgm_slider, &QSlider::valueChanged, this, &StartWidget::setBgm);
    connect(ui->effect_slider, &QSlider::valueChanged, this, &StartWidget::setEffect);
    connect(ui->btn_deleteID, &QPushButton::clicked, this, &StartWidget::deleteID);
    connect(ui->btn_logout, &QPushButton::clicked, this, &StartWidget::logOutID);
}

StartWidget::~StartWidget(){
    delete ui;
}

void StartWidget::toggleVolume(){
    if(ui->volume_group->isVisible()){
        ui->volume_group->hide();
    }
    else{
        ui->volume_group->show();
        ui->bgm_slider->setValue(SingletonManager<SoundManager>::instance().getBgmVolume() * 100);
        ui->effect_slider->setValue(SingletonManager<SoundManager>::instance().getEffectVolume() * 100);
    }
}

void StartWidget::exitSetting(){
    ui->volume_group->hide();
}

void StartWidget::muteBgm(){
    if(toggleBgm){
        originalBgm = ui->bgm_slider->value();
        ui->bgm_slider->setValue(0);
        SingletonManager<SoundManager>::instance().setBgmVolume(0.f);
        ui->bgm_button->setStyleSheet("color: white; border: 1px solid white; text-decoration: line-through;");

        toggleBgm = false;
    }
    else{
        ui->bgm_slider->setValue(originalBgm);
        SingletonManager<SoundManager>::instance().setEffectVolume(originalBgm / 100);
        ui->bgm_button->setStyleSheet("color: white; border: 1px solid white; text-decoration: none;");

        toggleBgm = true;
    }
}

void StartWidget::muteEffect(){
    if(toggleEffect){
        originalEffect = ui->effect_slider->value();
        ui->effect_slider->setValue(0);
        SingletonManager<SoundManager>::instance().setEffectVolume(0.f);
        ui->effect_button->setStyleSheet("color: white; border: 1px solid white; text-decoration: line-through;");

        toggleEffect = false;
    }
    else{
        ui->effect_slider->setValue(originalEffect);
        SingletonManager<SoundManager>::instance().setEffectVolume(originalEffect / 100);
        ui->effect_button->setStyleSheet("color: white; border: 1px solid white; text-decoration: none;");

        toggleEffect = true;
    }
}

void StartWidget::setBgm(){
    SingletonManager<SoundManager>::instance().setBgmVolume(ui->bgm_slider->value()/100.f);
}

void StartWidget::setEffect(){
    SingletonManager<SoundManager>::instance().setEffectVolume(ui->effect_slider->value()/100.f);
}

void StartWidget::deleteID(){
    SingletonManager<AuthManager>::instance().deleteAccount([=](){
        SingletonManager<DatabaseManager>::instance().deleteUserData();
        emit backLogin();
    },
    [=](QString error){

    });
}

void StartWidget::logOutID(){
    SingletonManager<DatabaseManager>::instance().logOutUser();
    SingletonManager<AuthManager>::instance().logOut();
    emit backLogin();
}
