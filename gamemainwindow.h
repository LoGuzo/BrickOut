#ifndef GAMEMAINWINDOW_H
#define GAMEMAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class BrickOut;
}
QT_END_NAMESPACE

class Scene;

class GameMainWindow : public QMainWindow
{
    Q_OBJECT

public:
    GameMainWindow(QWidget *parent = nullptr);
    ~GameMainWindow();

private:
    Ui::BrickOut            *ui;
    QStackedWidget          *scenes;
};
#endif // GAMEMAINWINDOW_H
