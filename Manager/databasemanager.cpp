#include "databasemanager.h"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>

DatabaseManager::DatabaseManager(QObject *parent)
    : QObject{parent}
{
    manager = new QNetworkAccessManager(this);
}

void DatabaseManager::serachUser(const QString& nickname, std::function<void(QString)> onSuccess){
    QUrl url("https://brickout-c4bd5-default-rtdb.firebaseio.com/users.json");

    QNetworkRequest request(url);
    QNetworkReply* reply = manager->get(request);

    connect(reply, &QNetworkReply::finished, this, [=]() {
        QByteArray response = reply->readAll();
        reply->deleteLater();

        QJsonDocument doc = QJsonDocument::fromJson(response);
        QJsonObject users = doc.object();

        for (const QString& key : users.keys()) {
            QJsonObject user = users[key].toObject();
            if (!user.contains("nickname") || !user.contains("clearTime"))
                continue;

            QString nick = user["nickname"].toString();

            if(nick != nickname)
                continue;

            QString timeStr = user["clearTime"].toString();

            onSuccess(timeStr);
        }
    });
}

void DatabaseManager::deleteUserData() {
    QString encodedEmail = player.getEmail();
    encodedEmail.replace(".", "__dot__").replace("@", "__at__");

    QUrl url("https://brickout-c4bd5-default-rtdb.firebaseio.com/users/" + encodedEmail + ".json");

    QNetworkRequest request(url);
    QNetworkReply* reply = manager->deleteResource(request);

    connect(reply, &QNetworkReply::finished, reply, [reply]() {
        reply->deleteLater();
        qDebug() << "유저 데이터 삭제 완료!";
    });
}

void DatabaseManager::logOutUser(){
    player = Player();
}

void DatabaseManager::uploadScore(const QString& time) {
    QString encodedEmail = player.getEmail();
    encodedEmail.replace(".", "__dot__").replace("@", "__at__");

    QUrl url("https://brickout-c4bd5-default-rtdb.firebaseio.com/users/" + encodedEmail + "/clearTime.json");

    QNetworkRequest getRequest(url);
    QNetworkReply* getReply = manager->get(getRequest);

    connect(getReply, &QNetworkReply::finished, this, [=]() {
        QByteArray response = getReply->readAll();
        getReply->deleteLater();

        bool shouldUpdate = false;
        float newTime = parseTimeString(time);

        if (response == "null") {
            // 저장된 기록이 없는 경우
            shouldUpdate = true;
        } else {
            QString oldTimeStr = QString(response).replace("\"", "");
            float oldTime = parseTimeString(oldTimeStr);

            if (newTime < oldTime) {
                shouldUpdate = true;
            }
        }

        if (shouldUpdate) {
            // 새 기록이 더 빠를 경우 → 저장
            QNetworkRequest putRequest(url);
            putRequest.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

            QByteArray jsonData = "\"" + time.toUtf8() + "\"";  // 문자열로 저장

            QNetworkReply* putReply = manager->put(putRequest, jsonData);
            connect(putReply, &QNetworkReply::finished, putReply, [putReply]() {
                putReply->deleteLater();
            });
        } else {
            qDebug() << "기록이 더 빠르지 않아서 업데이트 안 함.";
        }
    });
}

void DatabaseManager::fetchTopRankings(std::function<void(QList<QPair<QString, QString>>)> onResult) {
    QUrl url("https://brickout-c4bd5-default-rtdb.firebaseio.com/users.json");

    QNetworkRequest request(url);
    QNetworkReply* reply = manager->get(request);

    connect(reply, &QNetworkReply::finished, this, [reply, onResult]() {
        QByteArray response = reply->readAll();
        reply->deleteLater();

        QJsonDocument doc = QJsonDocument::fromJson(response);
        QJsonObject users = doc.object();

        struct RankEntry {
            QString nickname;
            QString timeStr;
            float timeSec;
        };

        QList<RankEntry> entries;

        for (const QString& key : users.keys()) {
            QJsonObject user = users[key].toObject();
            if (!user.contains("nickname") || !user.contains("clearTime"))
                continue;

            QString nickname = user["nickname"].toString();
            QString timeStr = user["clearTime"].toString();
            QStringList parts = timeStr.split(":");
            if (parts.size() != 2) continue;

            float sec = parts[0].toInt() * 60 + parts[1].toInt();
            entries.append({ nickname, timeStr, sec });
        }

        std::sort(entries.begin(), entries.end(), [](const RankEntry& a, const RankEntry& b) {
            return a.timeSec < b.timeSec;
        });

        QList<QPair<QString, QString>> top30;
        for (int i = 0; i < std::min(30, static_cast<int>(entries.size())); ++i)
            top30.append({ entries[i].nickname, entries[i].timeStr });

        onResult(top30);
    });
}

void DatabaseManager::fetchUserInfo(const QString& email)
{
    QString encodedEmail = email;
    encodedEmail.replace(".", "__dot__").replace("@", "__at__");
    QUrl url("https://brickout-c4bd5-default-rtdb.firebaseio.com/users/" + encodedEmail + ".json");

    QNetworkRequest request(url);
    QNetworkReply* reply = manager->get(request);

    connect(reply, &QNetworkReply::finished, [=]() {
        QByteArray response = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(response);
        QJsonObject obj = doc.object();

        if (reply->error() == QNetworkReply::NoError && obj.contains("nickname")) {
            QString nickname = obj["nickname"].toString();

            player = Player(email, nickname);
        }

        reply->deleteLater();
    });
}

void DatabaseManager::checkEmailAvailable(const QString& email, std::function<void(bool)> callback) {
    QString encodedEmail = email;
    encodedEmail.replace(".", "__dot__").replace("@", "__at__");

    QUrl url("https://brickout-c4bd5-default-rtdb.firebaseio.com/users/" + encodedEmail + ".json");

    QNetworkRequest request(url);
    QNetworkReply* reply = manager->get(request);

    connect(reply, &QNetworkReply::finished, [=]() {
        QByteArray response = reply->readAll();
        bool isAvailable = (response == "null");
        reply->deleteLater();
        callback(isAvailable);
    });
}

void DatabaseManager::checkNicknameAvailable(const QString& nickname, std::function<void(bool)> callback) {
    QUrl url("https://brickout-c4bd5-default-rtdb.firebaseio.com/users.json");

    QNetworkRequest request(url);
    QNetworkReply* reply = manager->get(request);

    connect(reply, &QNetworkReply::finished, [=]() {
        QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        QJsonObject allUsers = doc.object();

        bool exists = false;
        for (const auto& key : allUsers.keys()) {
            QJsonObject user = allUsers[key].toObject();
            if (user["nickname"].toString().toLower() == nickname.toLower()) {
                exists = true;
                break;
            }
        }

        reply->deleteLater();
        callback(!exists);  // true: 사용 가능, false: 중복
    });
}

float DatabaseManager::parseTimeString(const QString& timeStr) {
    QStringList parts = timeStr.split(":");
    if (parts.size() != 2) return 9999.0f; // 매우 큰 값으로 실패 처리

    int minutes = parts[0].toInt();
    int seconds = parts[1].toInt();
    return minutes * 60 + seconds;
}
