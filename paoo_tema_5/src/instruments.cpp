#include <music/instruments.hpp>
#include <iostream>

namespace music {

Instrument::Instrument(const std::string& name) : name_(name) {}

void Instrument::tune() const {
    std::cout << name_ << ": standard tuning\n";
}

Guitar::Guitar() : Instrument("Guitar") {}

void Guitar::play() const {
    std::cout << name_ << ": guitar play\n";
}

void Guitar::tune() const {
    std::cout << name_ << ": tuning guitar\n";
}

Piano::Piano() : Instrument("Piano") {}

void Piano::play() const {
    std::cout << name_ << ": piano play\n";
}

}
