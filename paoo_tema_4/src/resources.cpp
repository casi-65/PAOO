#include <music/resources.hpp>
#include <iostream>

Song::Song(const std::string& title) : title_(title) {
    std::cout << "[ctor] " << title_ << '\n';
}

Song::~Song() {
    std::cout << "[dtor] " << title_ << '\n';
}

Song* createSong(const std::string& title) {
    return new Song(title);
}

void connect(Speaker* speaker) {
    speaker->connected = true;
    std::cout << "[speaker] " << speaker->name << " connected\n";
}

void disconnect(Speaker* speaker) {
    if (!speaker->connected) {
        std::cout << "[speaker] ERROR: " << speaker->name << " is already disconnected\n";
        return;
    }
    speaker->connected = false;
    std::cout << "[speaker] " << speaker->name << " disconnected\n";
}

Connection::Connection(Speaker* speaker) : speaker_(speaker) {
    connect(speaker_);
}

Connection::Connection(Connection&& other) noexcept : speaker_(other.speaker_) {
    other.speaker_ = nullptr;
}

Connection::~Connection() {
    if (speaker_) disconnect(speaker_);
}

SharedConnection::SharedConnection(Speaker* speaker) : speaker_(speaker, disconnect) {
    connect(speaker);
}

long SharedConnection::useCount() const {
    return speaker_.use_count();
}
