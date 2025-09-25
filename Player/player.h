#ifndef PLAYER_H
#define PLAYER_H

#include <QString>

class Player
{
public:
    Player(){};
    Player(const QString &email, const QString &nickName);
    ~Player();

public:
    QString         getEmail() {return email;}
    QString         getNickName() {return nickName;}

    void            setEmail(const QString& _email) {email = _email;}
    void            setNickName(const QString& _nickname) {nickName = _nickname;}

private:
    QString         email;
    QString         nickName;
};

#endif // PLAYER_H
