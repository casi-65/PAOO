#include <music/playlist.hpp>
#include <iostream>

namespace music {

Playlist::Playlist(const std::string& name) : name_(name), songs_(nullptr), count_(0) {}

Playlist::Playlist(const Playlist& rhs)
    : name_(rhs.name_), songs_(new std::string[rhs.count_]), count_(rhs.count_) {
    for (int i = 0; i < count_; ++i) songs_[i] = rhs.songs_[i];
}

Playlist::Playlist(Playlist&& rhs) noexcept
    : name_(std::move(rhs.name_)), songs_(rhs.songs_), count_(rhs.count_) {
    rhs.songs_ = nullptr;
    rhs.count_ = 0;
}

Playlist::~Playlist() {
    delete[] songs_;
}

Playlist& Playlist::operator=(const Playlist& rhs) {
    std::cout << "[copy =] " << name_ << " = " << rhs.name_ << '\n';
    std::string* copy = new std::string[rhs.count_];
    for (int i = 0; i < rhs.count_; ++i) copy[i] = rhs.songs_[i];
    delete[] songs_;
    songs_ = copy;
    count_ = rhs.count_;
    name_ = rhs.name_;
    return *this;
}

Playlist& Playlist::operator=(Playlist&& rhs) noexcept {
    std::cout << "[move =] " << name_ << " = " << rhs.name_ << '\n';
    if (this != &rhs) {
        delete[] songs_;
        songs_ = rhs.songs_;
        count_ = rhs.count_;
        name_ = std::move(rhs.name_);
        rhs.songs_ = nullptr;
        rhs.count_ = 0;
    }
    return *this;
}

Playlist& Playlist::operator+=(const std::string& song) {
    std::string* bigger = new std::string[count_ + 1];
    for (int i = 0; i < count_; ++i) bigger[i] = songs_[i];
    bigger[count_] = song;
    delete[] songs_;
    songs_ = bigger;
    ++count_;
    return *this;
}

Playlist Playlist::operator+(const Playlist& rhs) const {
    Playlist result(*this);
    result.name_ += " + " + rhs.name_;
    for (int i = 0; i < rhs.count_; ++i) result += rhs.songs_[i];
    return result;
}

Playlist operator+(const std::string& song, const Playlist& p) {
    Playlist result(p.name_);
    result += song;
    for (int i = 0; i < p.count_; ++i) result += p.songs_[i];
    return result;
}

void Playlist::print() const {
    std::cout << name_ << " (" << count_ << " songs):";
    for (int i = 0; i < count_; ++i) std::cout << " [" << songs_[i] << "]";
    std::cout << '\n';
}

void Playlist::play() const {
    std::cout << "Playing ";
    print();
}

}
