#include "gamemainwindow.h"
#include "./ui_gamemainwindow.h"
#include "./Scene/scene.h"
#include "./Scene/startwidget.h"
#include "./Login/login.h"
#include "./Ranking/ranking.h"
#include "./Manager/databasemanager.h"
#include "./Manager/soundmanager.h"
#include "./Manager/singletonmanager.h"

GameMainWindow::GameMainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::BrickOut)
{
    ui->setupUi(this);

    scenes = new QStackedWidget(this);

    Login* login = new Login;
    StartWidget* start = new StartWidget;
    Scene* game = new Scene;
    Ranking* ranking = new Ranking;

    scenes->addWidget(login);
    scenes->addWidget(start);
    scenes->addWidget(game);
    scenes->addWidget(ranking);

    connect(login, &Login::successedSignIn, this, [=]() {
        scenes->setCurrentWidget(start);
    });

    connect(start, &StartWidget::startClicked, this, [=]() {
        scenes->setCurrentWidget(game);
    });

    connect(start, &StartWidget::rankingClicked, this, [=]() {
        scenes->setCurrentWidget(ranking);
    });

    connect(start, &StartWidget::backLogin, this, [=]() {
        scenes->setCurrentWidget(login);
    });

    connect(game, &Scene::homeClicked, this, [=]() {
        scenes->setCurrentWidget(start);
    });

    connect(ranking, &Ranking::backClicked, this, [=]() {
        scenes->setCurrentWidget(start);
    });

    SingletonManager<SoundManager>::instance().playBgm(":/resources/start_music.wav");

    setCentralWidget(scenes);
}

GameMainWindow::~GameMainWindow()
{
    delete ui;
}
