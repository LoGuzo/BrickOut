#ifndef RANKING_H
#define RANKING_H

#include <QWidget>
#include "../Player/player.h"
#include <QTableWidgetItem>

QT_BEGIN_NAMESPACE
namespace Ui {
class Ranking;
}
QT_END_NAMESPACE

class Ranking : public QWidget
{
    Q_OBJECT

public:
    Ranking(QWidget *parent = nullptr);
    ~Ranking();

public:
    void                    list_init();
    void                    register_player(const QString& nickname, const QString& time);

protected:
    virtual void            showEvent(QShowEvent* event) override;

private:
    int                     parseTimeString(const QString& time);

public slots:
    void                    searchUser();

private:
    Ui::Ranking             *ui;

    QTableWidgetItem        *rankItem;
    QTableWidgetItem        *nameItem;
    QTableWidgetItem        *timeItem;

    int                     player_num;

signals:
    void                    backClicked();
};
#endif // RANKING_H
