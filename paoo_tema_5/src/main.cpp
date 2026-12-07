#include <music/instruments.hpp>
#include <music/playlist.hpp>
#include <iostream>
#include <utility>

namespace radio {
void play() {
    std::cout << "radio: radio play\n";
}
}

int main() {
    std::cout << "--- 1. Operator overloading ---\n";
    music::Playlist rock("Rock"), pop("Pop"), mix;
    rock += "Song 1";
    (pop += "Song 2") += "Song 3";
    rock.print();
    pop.print();

    mix = rock;
    std::cout << "mix: "; mix.print();
    mix = rock + pop;
    std::cout << "mix: "; mix.print();
    mix = "Intro" + rock;
    std::cout << "mix: "; mix.print();
    mix = std::move(pop);
    std::cout << "mix: "; mix.print();
    std::cout << "pop: "; pop.print();

    std::cout << "\n--- 2. Inheritance and virtual functions ---\n";
    music::Guitar guitar;
    music::Piano piano;
    music::Instrument* instruments[] = {&guitar, &piano};
    for (music::Instrument* i : instruments) {
        i->tune();
        i->play();
    }

    std::cout << "\n--- 2. Interface: different classes, same call ---\n";
    music::Playable* items[] = {&guitar, &piano, &rock};
    for (music::Playable* p : items) p->play();

    std::cout << "\n--- 3. Namespaces ---\n";
    radio::play();
    using music::Piano;
    Piano piano2;
    piano2.play();
    {
        using namespace music;
        Guitar guitar2;
        guitar2.play();
    }

#ifdef SHOW_ERRORS
    music::Instrument instrument("Bass");
    music::Playable playable;
    Guitar guitar3;
#endif
}
