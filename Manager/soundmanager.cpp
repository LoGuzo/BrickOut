#include "soundmanager.h"

void SoundManager::playSound(const QString& filePath){
    for(QSoundEffect* effect : effects){
        if (!effect->isPlaying()) {
            effect->setSource(QUrl::fromLocalFile(filePath));
            effect->setLoopCount(1);
            effect->setVolume(effectVolume);
            effect->play();
            return;
        }
    }

    QSoundEffect* newEffect = new QSoundEffect;
    newEffect->setSource(QUrl::fromLocalFile(filePath));
    newEffect->setLoopCount(1);
    newEffect->setVolume(effectVolume);
    newEffect->play();
    effects.append(newEffect);
}


void SoundManager::setEffectVolume(const float& _effectVolume){
    effectVolume = _effectVolume;
    for(QSoundEffect* effect : effects){
        effect->setVolume(effectVolume);
    }
}

void SoundManager::setBgmVolume(const float& _bgmVolume){
    bgmVolume = _bgmVolume;
    mainBgm.setVolume(_bgmVolume);
}

void SoundManager::playBgm(const QString& filePath){
    mainBgm.setSource(QUrl::fromLocalFile(filePath));
    mainBgm.setLoopCount(QSoundEffect::Infinite);
    mainBgm.setVolume(bgmVolume);
    mainBgm.play();
}

void SoundManager::stopAllEffects(){
    for (QSoundEffect* effect : effects) {
        if (effect->isPlaying()) {
            effect->stop();
        }
    }
}
