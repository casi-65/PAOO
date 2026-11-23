#pragma once
#include <string>

class Playlist {
public:
    explicit Playlist(const std::string& name = "Untitled");
    Playlist(const Playlist& rhs);
    ~Playlist();

    Playlist& operator=(const Playlist& rhs);       
    Playlist& operator+=(const std::string& song); 
    void print() const;

private:
    static std::string* copyOf(const std::string* src, int count, int size);

    std::string name_;
    std::string* songs_;
    int count_;
};

class PremiumPlaylist : public Playlist {
public:
    PremiumPlaylist(const std::string& name, const std::string& owner);
    PremiumPlaylist(const PremiumPlaylist& rhs);
    PremiumPlaylist& operator=(const PremiumPlaylist& rhs);
    void print() const;

private:
    std::string owner_;
};
