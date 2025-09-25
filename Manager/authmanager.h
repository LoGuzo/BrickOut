#ifndef AUTHMANAGER_H
#define AUTHMANAGER_H

#include<QString>
#include<QNetworkAccessManager>
#include <functional>

class AuthManager
{
public:
    AuthManager();

public:
    void                        login(const QString& email, const QString& password,
                                std::function<void(QString idToken, QString uid)> onSuccess,
                                std::function<void(QString error)> onError);

    void                        signup(const QString& email, const QString& password, const QString& nickname,
                                std::function<void(QString idToken, QString uid)> onSuccess,
                                std::function<void(QString error)> onError);

    void                        deleteAccount(std::function<void()> onSuccess,
                                std::function<void(QString)> onError);

    void                        saveUserInfo(const QString& email, const QString& nickname);

    void                        logOut() {nowIdToken.clear();}

private:
    QNetworkAccessManager       *manager;
    QString                     nowIdToken;
    QString                     apiKey;
};

#endif // AUTHMANAGER_H
