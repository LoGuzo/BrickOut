#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QJsonObject>
#include "../Player/player.h"

class DatabaseManager : public QObject
{
    Q_OBJECT
public:
    explicit DatabaseManager(QObject *parent = nullptr);

public:
    void                        serachUser(const QString& nickname, std::function<void(QString)> onSuccess);
    void                        uploadScore(const QString& time);
    void                        fetchUserInfo(const QString& email);
    void                        checkEmailAvailable(const QString& email, std::function<void(bool)> callback);
    void                        checkNicknameAvailable(const QString& nickname, std::function<void(bool)> callback);
    void                        fetchTopRankings(std::function<void(QList<QPair<QString, QString>>)> onResult);
    void                        deleteUserData();
    void                        logOutUser();

private:
    float                       parseTimeString(const QString& timeStr);

private:
    QNetworkAccessManager       *manager;
    Player                      player;
};

#endif // DATABASEMANAGER_H
