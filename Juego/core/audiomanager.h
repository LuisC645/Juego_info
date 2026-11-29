#ifndef AUDIOMANAGER_H
#define AUDIOMANAGER_H

#include <QMediaPlayer>
#include <QAudioOutput>

class AudioManager
{
private:

    QMediaPlayer* menuMusic;
    QMediaPlayer* gameMusic;
    QMediaPlayer* throwSound;
    QMediaPlayer* hitSound;

    // Crea reproductor con volumen y archivo
    QMediaPlayer* createPlayer(const QString& file, float volume, bool loop);

public:

    // Inicializa recursos de audio
    AudioManager();

    // Libera reproductores
    ~AudioManager();

    // Musica del menu
    void playMenuMusic();

    // Musica de la pelea
    void playGameMusic();

    // Sonido de banana lanzada
    void playThrowSound();

    // Sonido de golpe
    void playHitSound();
};

#endif // AUDIOMANAGER_H
