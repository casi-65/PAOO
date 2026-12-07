#pragma once
#include <string>

namespace music {

class Playable {
public:
    virtual void play() const = 0;
    virtual ~Playable() = default;
};

class Instrument : public Playable {
public:
    explicit Instrument(const std::string& name);
    virtual void tune() const;

protected:
    std::string name_;
};

class Guitar : public Instrument {
public:
    Guitar();
    void play() const override;
    void tune() const override;
};

class Piano : public Instrument {
public:
    Piano();
    void play() const override;
};

}
