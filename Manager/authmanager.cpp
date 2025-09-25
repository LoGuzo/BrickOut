#include "authmanager.h"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>

AuthManager::AuthManager() {
    manager = new QNetworkAccessManager();

    apiKey = "AIzaSyBptesGIXf69W94SU1G_KlrCxdAVUG5pj0";
}

void AuthManager::login(const QString& email, const QString& password,
                        std::function<void(QString idToken, QString uid)> onSuccess,
                        std::function<void(QString)> onError)
{
    QUrl url("https://identitytoolkit.googleapis.com/v1/accounts:signInWithPassword?key=" + apiKey);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject json;
    json["email"] = email;
    json["password"] = password;
    json["returnSecureToken"] = true;

    QNetworkReply* reply = manager->post(request, QJsonDocument(json).toJson());

    QObject::connect(reply, &QNetworkReply::finished, [=]() {
        QByteArray response = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(response);

        if (reply->error() == QNetworkReply::NoError && doc.isObject()) {
            QJsonObject obj = doc.object();
            QString idToken = obj["idToken"].toString();
            nowIdToken = idToken;
            QString uid = obj["localId"].toString();
            onSuccess(idToken, uid);
        } else {
            onError("아이디가 없습니다.");
        }

        reply->deleteLater();
    });
}

void AuthManager::signup(const QString& email, const QString& password, const QString& nickname,
                         std::function<void(QString idToken, QString uid)> onSuccess,
                         std::function<void(QString)> onError)
{
    QUrl url("https://identitytoolkit.googleapis.com/v1/accounts:signUp?key=" + apiKey);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject json;
    json["email"] = email;
    json["password"] = password;
    json["returnSecureToken"] = true;

    QNetworkReply* reply = manager->post(request, QJsonDocument(json).toJson());

    QObject::connect(reply, &QNetworkReply::finished, [=]() {
        QByteArray response = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(response);

        if (reply->error() == QNetworkReply::NoError && doc.isObject()) {
            QJsonObject obj = doc.object();
            QString idToken = obj["idToken"].toString();
            QString uid = obj["localId"].toString();
            saveUserInfo(email, nickname);           // 여기서 닉네임 DB 저장
            onSuccess(idToken, uid);
        }
        else {
            QString errorMsg = reply->errorString();  // 기본 에러

            if (doc.isObject()) {
                QJsonObject obj = doc.object();
                if (obj.contains("error")) {
                    QJsonObject errObj = obj["error"].toObject();
                    if (errObj.contains("message")) {
                        errorMsg = errObj["message"].toString();
                        onError(errorMsg);
                    }
                }
            }
        }

        reply->deleteLater();
    });
}

void AuthManager::deleteAccount(std::function<void()> onSuccess,
                                std::function<void(QString)> onError) {
    QUrl url("https://identitytoolkit.googleapis.com/v1/accounts:delete?key=" + apiKey);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject json;
    json["idToken"] = nowIdToken;

    QNetworkReply* reply = manager->post(request, QJsonDocument(json).toJson());

    QObject::connect(reply, &QNetworkReply::finished, reply, [reply, onSuccess, onError]() {
        QByteArray response = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(response);

        if (reply->error() == QNetworkReply::NoError) {
            onSuccess();
        } else {
            QString err = doc.object().value("error").toObject().value("message").toString();
            onError(err);
        }
        reply->deleteLater();
    });
}

void AuthManager::saveUserInfo(const QString& email, const QString& nickname) {
    QJsonObject user;
    user["email"] = email;
    user["nickname"] = nickname;

    QJsonDocument doc(user);
    QString encodedEmail = email;
    encodedEmail.replace(".", "__dot__").replace("@", "__at__");
    QUrl url("https://brickout-c4bd5-default-rtdb.firebaseio.com/users/" + encodedEmail + ".json");

    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QNetworkReply* reply = manager->put(request, doc.toJson());

    QObject::connect(reply, &QNetworkReply::finished, [reply]() {
        qDebug() << "유저 정보 저장 완료";
        reply->deleteLater();
    });
}

