#include "audiomanager.h"

// Inicializa recursos de audio
AudioManager::AudioManager()
{
    menuMusic = createPlayer("menu.wav", 0.5f, true);
    gameMusic = createPlayer("game.wav", 0.4f, true);
    throwSound = createPlayer("throw.wav", 0.8f, false);
    hitSound = createPlayer("hit.wav", 1.0f, false);
}

// Libera reproductores
AudioManager::~AudioManager()
{
    delete menuMusic;
    delete gameMusic;
    delete throwSound;
    delete hitSound;
}

// Crea reproductor con volumen y archivo
QMediaPlayer* AudioManager::createPlayer(const QString& file, float volume, bool loop)
{
    QMediaPlayer* player = new QMediaPlayer();
    QAudioOutput* output = new QAudioOutput(player);

    player->setAudioOutput(output);
    output->setVolume(volume);
    player->setSource(QUrl("qrc:/new/prefix1/resources/" + file));

    // Musica en bucle
    if(loop){ player->setLoops(QMediaPlayer::Infinite); }

    return player;
}

// Musica del menu
void AudioManager::playMenuMusic()
{
    gameMusic->stop();
    menuMusic->play();
}

// Musica de la pelea
void AudioManager::playGameMusic()
{
    menuMusic->stop();
    gameMusic->setPosition(0);
    gameMusic->play();
}

// Sonido de banana lanzada
void AudioManager::playThrowSound()
{
    throwSound->setPosition(0);
    throwSound->play();
}

// Sonido de golpe
void AudioManager::playHitSound()
{
    hitSound->setPosition(0);
    hitSound->play();
}
