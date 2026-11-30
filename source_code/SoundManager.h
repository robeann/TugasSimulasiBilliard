#ifndef SOUND_MANAGER_H
#define SOUND_MANAGER_H

#include <SFML/Audio.hpp>
#include <string>
#include <vector>

enum class SoundEffect {
    CueHit,
    BallCollision,
    CushionHit,
    Pocket,
    Count
};

// Memuat berkas suara satu kali, lalu memutarnya lewat kolam (pool) sf::Sound
// sehingga beberapa suara dapat berbunyi bersamaan (mis. break shot).
// Dimiliki oleh Game; PhysicsEngine memakainya melalui pointer.
// Bila berkas suara tidak ditemukan, game tetap berjalan tanpa suara.
class SoundManager {
public:
    SoundManager();

    // Mengembalikan true bila seluruh efek berhasil dimuat.
    bool load();

    // volume: 0.0 (senyap) sampai 1.0 (penuh), diskalakan ke 0-100 milik SFML.
    // pitch: 1.0 normal; variasi kecil membuat suara tidak terdengar monoton.
    void play(SoundEffect effect, float volume = 1.f, float pitch = 1.f);

    void setMuted(bool muted);
    void toggleMute();
    bool isMuted() const { return muted; }

private:
    static const size_t VOICE_COUNT = 24;

    bool loadEffect(SoundEffect effect, const std::string& fileName);

    std::vector<sf::SoundBuffer> buffers;   // ukuran tetap; tidak di-resize setelah konstruksi
    std::vector<bool> loaded;
    std::vector<sf::Sound> voices;
    size_t nextVoice;
    std::string folder;
    bool muted;
};

#endif
