#pragma once
#include <memory>
#include <string>

class Song {
public:
    explicit Song(const std::string& title);
    ~Song();

private:
    std::string title_;
};

Song* createSong(const std::string& title);

struct Speaker {
    std::string name;
    bool connected;
};
void connect(Speaker* speaker);
void disconnect(Speaker* speaker);

class Connection {
public:
    explicit Connection(Speaker* speaker);
    Connection(Connection&& other) noexcept;
    ~Connection();
#ifdef SHOW_BUGS
    Connection(const Connection&) = default;
#else
    Connection(const Connection&) = delete;
    Connection& operator=(const Connection&) = delete;
#endif

private:
    Speaker* speaker_;
};

class SharedConnection {
public:
    explicit SharedConnection(Speaker* speaker);
    long useCount() const;

private:
    std::shared_ptr<Speaker> speaker_;
};
