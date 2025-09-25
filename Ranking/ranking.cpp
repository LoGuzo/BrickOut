#include "ranking.h"
#include "./ui_ranking.h"
#include "../Manager/singletonmanager.h"
#include "../Manager/databasemanager.h"

Ranking::Ranking(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Ranking), player_num(0)
{
    ui->setupUi(this);
    connect(ui->btn_back, &QPushButton::clicked, this, [=](){
        emit backClicked();
    });

    connect(ui->btn_search,&QPushButton::clicked, this, &Ranking::searchUser);

    list_init();
}

void Ranking::register_player(const QString& nickname, const QString& time){
    int row = ui->List->rowCount();
    ui->List->insertRow(row);

    QTableWidgetItem* rankItem = new QTableWidgetItem();  // 순위는 나중에 갱신
    QTableWidgetItem* nameItem = new QTableWidgetItem(nickname);
    QTableWidgetItem* timeItem = new QTableWidgetItem(time);

    // 정렬을 위해 초 단위로 변환 후 setData
    int timeSec = parseTimeString(time);
    timeItem->setData(Qt::UserRole, timeSec);

    rankItem->setTextAlignment(Qt::AlignCenter);
    nameItem->setTextAlignment(Qt::AlignCenter);
    timeItem->setTextAlignment(Qt::AlignCenter);

    ui->List->setItem(player_num,0,rankItem);
    ui->List->setItem(player_num,1,nameItem);
    ui->List->setItem(player_num,2,timeItem);

    ui->List->sortItems(2);

    for(int i = 0; i < ui->List->rowCount(); i++){
        QTableWidgetItem* new_rank = new QTableWidgetItem(QString::number(i + 1));
        new_rank->setTextAlignment(Qt::AlignCenter);
        ui->List->setItem(i, 0, new_rank);

        QColor color;
        if(i == 0){
            color = "#b4b038";
        }
        else if(i == 1){
            color = "#C0C0C0";
        }
        else if(i == 2){
            color = "#CD7F32";
        }
        else{
            color = Qt::transparent;
        }
        new_rank ->setBackground(color);
    }
    player_num = ui->List->rowCount();
}

void Ranking::searchUser(){
    QString nick = ui->edit_nick->text();

    SingletonManager<DatabaseManager>::instance().serachUser(nick, [&](QString findTime){
        ui->label_time->setText("Time > "+findTime);
    });

}

void Ranking::showEvent(QShowEvent* event){
    QWidget::showEvent(event);
    ui->List->clearContents();
    ui->List->setRowCount(0);
    player_num = 0;

    ui->edit_nick->clear();
    ui->label_time->setText("Time > ");

    SingletonManager<DatabaseManager>::instance().fetchTopRankings([=](QList<QPair<QString, QString>> rankings) {
        for (const auto& entry : rankings) {
            register_player(entry.first, entry.second);
        }
    });
}

void Ranking::list_init(){
    ui->List->setStyleSheet(
        "QHeaderView::section {"
        "background-color: #222;"
        "color: white;"
        "padding: 6px;"
        "border: 1px solid white;"
        "font: bold 12px 'Fixedsys';"
        "}"
        "QTableWidget {"
        "background-color: transparent;"
        "color: white;"
        "gridline-color: white;"
        "font: 12px 'Fixedsys';"
        "}"
        );

    ui->List->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

Ranking::~Ranking()
{
    delete ui;
}

int Ranking::parseTimeString(const QString& time) {
    QStringList parts = time.split(":");
    if (parts.size() != 2) return 9999;
    return parts[0].toInt() * 60 + parts[1].toInt();
}
