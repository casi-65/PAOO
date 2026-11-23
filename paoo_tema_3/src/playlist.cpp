#include <music/playlist.hpp>
#include <iostream>

Playlist::Playlist(const std::string& name) : name_(name), songs_(nullptr), count_(0) {}

Playlist::Playlist(const Playlist& rhs)
    : name_(rhs.name_), songs_(copyOf(rhs.songs_, rhs.count_, rhs.count_)), count_(rhs.count_) {
    std::cout << "[copy ctor] " << name_ << '\n';
}

Playlist::~Playlist() {
    delete[] songs_;
}

Playlist& Playlist::operator=(const Playlist& rhs) {
    std::cout << "[copy =] " << name_ << " = " << rhs.name_ << '\n';
#ifdef SHOW_BUGS
    delete[] songs_;  
    songs_ = copyOf(rhs.songs_, rhs.count_, rhs.count_);
#else
    std::string* orig = songs_;
    songs_ = copyOf(rhs.songs_, rhs.count_, rhs.count_);  
    delete[] orig;                                       
#endif
    name_ = rhs.name_;
    count_ = rhs.count_;
    return *this;
}

Playlist& Playlist::operator+=(const std::string& song) {
    std::string* bigger = copyOf(songs_, count_, count_ + 1);
    bigger[count_] = song;
    delete[] songs_;
    songs_ = bigger;
    ++count_;
    return *this;
}

void Playlist::print() const {
    std::cout << name_ << " (" << count_ << " songs):";
    for (int i = 0; i < count_; ++i) std::cout << " [" << songs_[i] << "]";
    std::cout << '\n';
}

std::string* Playlist::copyOf(const std::string* src, int count, int size) {
    if (size == 0) return nullptr;
    std::string* dst = new std::string[size];
    for (int i = 0; i < count; ++i) dst[i] = src[i];
    return dst;
}

PremiumPlaylist::PremiumPlaylist(const std::string& name, const std::string& owner)
    : Playlist(name), owner_(owner) {}

#ifdef SHOW_BUGS
PremiumPlaylist::PremiumPlaylist(const PremiumPlaylist& rhs) : owner_(rhs.owner_) {} 
#else
PremiumPlaylist::PremiumPlaylist(const PremiumPlaylist& rhs) : Playlist(rhs), owner_(rhs.owner_) {}
#endif

PremiumPlaylist& PremiumPlaylist::operator=(const PremiumPlaylist& rhs) {
#ifndef SHOW_BUGS
    Playlist::operator=(rhs); 
#endif
    owner_ = rhs.owner_;
    return *this;
}

void PremiumPlaylist::print() const {
    std::cout << "<" << owner_ << "> ";
    Playlist::print();
}
