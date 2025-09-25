#ifndef STARTWIDGET_H
#define STARTWIDGET_H

#include <QWidget>
#include <QObject>

QT_BEGIN_NAMESPACE
namespace Ui {
class Start;
}
QT_END_NAMESPACE

class StartWidget : public QWidget
{
    Q_OBJECT

public:
    explicit StartWidget(QWidget *parent = nullptr);
    ~StartWidget();

public slots:
    void            toggleVolume();
    void            exitSetting();
    void            muteBgm();
    void            muteEffect();
    void            setBgm();
    void            setEffect();
    void            deleteID();
    void            logOutID();

private:
    Ui::Start       *ui;
    double          originalBgm;
    bool            toggleBgm;

    double          originalEffect;
    bool            toggleEffect;

signals:
    void            startClicked();
    void            rankingClicked();
    void            backLogin();
};

#endif // STARTWIDGET_H
