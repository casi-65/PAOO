#pragma once
#include <music/instruments.hpp>
#include <string>

namespace music {

class Playlist : public Playable {
public:
    explicit Playlist(const std::string& name = "Untitled");
    Playlist(const Playlist& rhs);
    Playlist(Playlist&& rhs) noexcept;
    ~Playlist();

    Playlist& operator=(const Playlist& rhs);
    Playlist& operator=(Playlist&& rhs) noexcept;
    Playlist& operator+=(const std::string& song);
    Playlist operator+(const Playlist& rhs) const;
    friend Playlist operator+(const std::string& song, const Playlist& p);

    void print() const;
    void play() const override;

private:
    std::string name_;
    std::string* songs_;
    int count_;
};

}
