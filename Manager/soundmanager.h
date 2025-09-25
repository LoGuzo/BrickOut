#ifndef SOUNDMANAGER_H
#define SOUNDMANAGER_H

#include <QSoundEffect>
#include <QVector>

class SoundManager
{
public:
    void                        playSound(const QString& filePath);
    void                        playBgm(const QString& filePath);
    void                        stopAllEffects();

    void                        setEffectVolume(const float& _effectVolume);
    float                       getEffectVolume() {return effectVolume;}

    void                        setBgmVolume(const float& _bgmVolume);
    float                       getBgmVolume() {return bgmVolume;}

private:
    QVector<QSoundEffect*>      effects;
    QSoundEffect                mainBgm;

    float                       effectVolume = 1.f;
    float                       bgmVolume = 1.f;
};

#endif // SOUNDMANAGER_H
