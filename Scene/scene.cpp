#include "scene.h"
#include <QTimer>
#include "./ui_gameWidget.h"
#include "../Manager/collisionmanager.h"
#include "../Manager/singletonmanager.h"
#include "../GameObject/gameobject.h"
#include "../GameObject/ballobject.h"
#include "../GameObject/playerobject.h"
#include "../Manager/databasemanager.h"
#include "../Manager/singletonmanager.h"
#include "../Manager/factorymanager.h"
#include "../Manager/soundmanager.h"

Scene::Scene(QWidget *parent)
    : player(nullptr)
    , ui(new Ui::GameWidget)
    , gameState(E_GameState::E_Paused)
    , startTime(0.f)
    , lastFrameTime(0)
    , curStage(1)
    , maxStage(3)
    , brickCount(0)
    , maxBrickCnt(10)
{
    ui->setupUi(this);
    ui->group_clear->hide();
    ui->group_gameover->hide();

    frameTimer.start();
    lastFrameTime = frameTimer.elapsed();

    for(int i=1;i<4;i++){
        brickCntPerStage.insert(i, i*maxBrickCnt);
    }

    setFocusPolicy(Qt::StrongFocus);

    gameLoop = new QTimer(this);
    connect(gameLoop, &QTimer::timeout, this, &Scene::updateGame);
    gameLoop->start(16);

    connect(ui->btn_newGame, &QPushButton::clicked, this, &Scene::newGame);
    connect(ui->btn_clear, &QPushButton::clicked, this, [=](){
        onExit();
        emit homeClicked();
    });
    connect(ui->btn_gameover, &QPushButton::clicked, this, [=](){
        onExit();
        emit homeClicked();
    });
}

Scene::~Scene(){
    delete ui;
    deleteObjects();
}

void Scene::initialize(){
    player = static_cast<PlayerObject*>(SingletonManager<FactoryManager>::instance().objectFactory(this, Enum::E_ObjectType::E_Player, QRect()));
    ball = static_cast<BallObject*>(SingletonManager<FactoryManager>::instance().objectFactory(this, Enum::E_ObjectType::E_Ball, QRect()));

    addGameobject(ball);
    addGameobject(player);

    for(Gameobject* gameObject : gameObjects){
        if(!gameObject)
            continue;
        gameObject->initialize();
    }
}

void Scene::updateGame(){
    qint64 now = frameTimer.elapsed(); // 지금 시간(ms)
    float deltaTime = (now - lastFrameTime) / 1000.0f; // 초 단위로 변환
    lastFrameTime = now;

    startTime += deltaTime;

    if(gameState == E_GameState::E_Wait && startTime > 4.f)
    {
        gameState = E_GameState::E_Start;
        startTime = 0.f;
    }

    if(gameState != E_GameState::E_Start){
        int cnt = 4 - startTime;
        ui->label_count->setText(QString::number(cnt));
        return;
    }
    else
    {
        if(ui->label_count->isVisible()){
            ui->label_count->hide();
        }
        setupTimerLabel();
    }
    for(Gameobject* gameObject : gameObjects){
        if(!gameObject)
            continue;
        gameObject->update(deltaTime);
    }

    SingletonManager<CollisionManager>::instance().update();
    destroy();

    update();
}

void Scene::destroy(){
    for(auto iter = gameObjects.begin();iter != gameObjects.end();){
        if((*iter)->getState() == Gameobject::E_State::E_Dead){
            Gameobject* deleteObject = (*iter);
            iter = gameObjects.erase(iter);

            zeroMemory(deleteObject);

            continue;
        }

        iter++;
    }
}

void Scene::onEnter(){
    startTime = 0.f;
    curStage = 1;
    gameState = E_GameState::E_Wait;
    SingletonManager<CollisionManager>::instance().setScene(this);
    SingletonManager<SoundManager>::instance().playSound(":/resources/gamecountdown.wav");
    initialize();
    resetPlayer();
    ui->label_count->show();
    ui->group_clear->hide();
    ui->group_gameover->hide();
    setupStage();
}

void Scene::onExit(){
    gameState = E_GameState::E_Paused;
    SingletonManager<CollisionManager>::instance().setScene(nullptr);
    ui->label_timer->setText("Time > ");
    deleteObjects();
    lastFrameTime = 0.f;
    curStage = 1;
    brickCount = 0;
}

void Scene::paintEvent(QPaintEvent* event) {
    QPainter p(this);
    p.drawPixmap(this->rect(), QPixmap(":/resources/background.png"));
    for (Gameobject* obj : gameObjects) {
        obj->render(p);
    }
}

void Scene::keyPressEvent(QKeyEvent *event){
    player->pressKeyEvent(event);
}

void Scene::keyReleaseEvent(QKeyEvent *event){
    player->releaseKeyEvent(event);
}

void Scene::showEvent(QShowEvent* event){
    onEnter();
    QWidget::showEvent(event);
}

void Scene::setupStage(){
    auto iter = brickCntPerStage.find(curStage);

    if(iter == brickCntPerStage.end())
        return;

    brickCount = iter.value();
    int brickCol = iter.value() / maxBrickCnt;
    int widthSize = this->width() / 10;
    int heightSize = this->height() / 10;

    for(int i = 0; i < brickCol; i++){
        for(int j = 0; j < maxBrickCnt; j++){
            Gameobject * newObject = SingletonManager<FactoryManager>::instance().objectFactory(
                this, Enum::E_ObjectType::E_Brick, QRect(widthSize*j, heightSize*i, widthSize, heightSize - 15));

            newObject->setColor(QBrush(static_cast<Qt::GlobalColor>(7+i)));
            addGameobject(newObject);
        }
    }
}

void Scene::clearGame(){
    gameState = E_GameState::E_GameClear;
    ui->group_clear->show();

    QString fullText = ui->label_timer->text();
    QString timeOnly = fullText.mid(7);

    ui->label_clearTime->setText(timeOnly);

    SingletonManager<DatabaseManager>::instance().uploadScore(timeOnly);
}

void Scene::gameOver(){
    gameState = E_GameState::E_GameOver;
    SingletonManager<SoundManager>::instance().playSound(":/resources/gameover.wav");
    ui->group_gameover->show();
}

void Scene::newGame(){
    deleteObjects();
    gameObjects.clear();
    gameState = E_GameState::E_Wait;
    onEnter();
    ui->label_timer->setText("Time > ");
    update();
}

void Scene::deleteObjects(){
    for(Gameobject* gameObject : gameObjects){
        zeroMemory(gameObject);
    }
    gameObjects.clear();
}

void Scene::setupTimerLabel(){
    // 시간 출력
    int totalSec = static_cast<int>(startTime);
    int min = totalSec / 60;
    int sec = totalSec % 60;

    QString text = QString("Time > %1 : %2")
                       .arg(min, 2, 10, QChar('0'))
                       .arg(sec, 2, 10, QChar('0'));

    ui->label_timer->setText(text);
}

void Scene::resetPlayer(){
    player->getRect().setRect(320,500,200,20);
    ball->getRect().setRect(400, 350, 10, 10);
    ball->setVelocity(QPointF(0, 150) * (1.1f * (curStage)));
    ball->setFirestVelocity();

}

void Scene::clearStage(){
    SingletonManager<SoundManager>::instance().playSound(":/resources/achievement.wav");
    if(curStage == maxStage){
        clearGame();
        return;
    }

    curStage++;
    resetPlayer();
    setupStage();
}


void Scene::destroyBrick(){
    if(--brickCount == 0) {
        clearStage();
        return;
    }
}


void Scene::addGameobject(Gameobject* gameObject){
    if(!gameObject)
        return;

    gameObjects.push_back(gameObject);
}
