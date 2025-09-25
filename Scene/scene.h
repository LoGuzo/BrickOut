#ifndef SCENE_H
#define SCENE_H
#include "../Header.h"
#include <QWidget>
#include <QElapsedTimer>
#include <QMap>

QT_BEGIN_NAMESPACE
namespace Ui {
class GameWidget;
}
QT_END_NAMESPACE

class Gameobject;
class PlayerObject;
class BallObject;

class Scene : public QWidget
{
    Q_OBJECT

    enum class E_GameState
    {
        E_Start,
        E_Paused,
        E_Wait,
        E_GameOver,
        E_GameClear,
    };

public:
    Scene(QWidget *parent = nullptr);
    ~Scene();

public:
    virtual void                initialize();
    virtual void                updateGame();
    virtual void                destroy();

    virtual void                onEnter();
    virtual void                onExit();

    virtual void                paintEvent(QPaintEvent *event) override;

protected:
    virtual void                keyPressEvent(QKeyEvent *event) override;
    virtual void                keyReleaseEvent(QKeyEvent *event) override;
    virtual void                showEvent(QShowEvent* event) override;

public:
    void                        addGameobject(Gameobject* gameObject);
    std::vector<Gameobject*>    getGameobjects() {return gameObjects;}
    BallObject                  *getBallobject() {return ball;}
    void                        clearStage();
    void                        destroyBrick();
    void                        gameOver();

private:
    void                        setupStage();
    void                        clearGame();
    void                        resetPlayer();
    void                        setupTimerLabel();
    void                        newGame();
    void                        deleteObjects();

private:
    Ui::GameWidget              *ui;

    E_GameState                 gameState;

    std::vector<Gameobject*>    gameObjects;
    QMap<int, int>              brickCntPerStage;

    PlayerObject                *player;
    BallObject                  *ball;

    QTimer                      *gameLoop;
    QElapsedTimer               frameTimer;
    qint64                      lastFrameTime;

    float                       startTime;

    int                         curStage;
    int                         maxStage;
    int                         brickCount;
    int                         maxBrickCnt;

signals:
    void                        homeClicked();
};

#endif // SCENE_H
