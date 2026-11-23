#include <music/playlist.hpp>
#include <iostream>

int main() {
    std::cout << "--- Item 10: return a reference to *this ---\n";
    Playlist a("A"), b("B"), c("C");
    (c += "Song 1") += "Song 2";  
    a = b = c;                    
    std::cout << "a: "; a.print();
    std::cout << "b: "; b.print();

    std::cout << "\n--- Item 11: assignment to self ---\n";
    Playlist rock("Rock");
    rock += "Song 1";
    rock += "Song 2";
    Playlist& sameRock = rock;
    rock = sameRock;  
    rock.print();

    std::cout << "\n--- Item 12: copy all parts of an object ---\n";
    PremiumPlaylist mine("Mine", "Casi");
    mine += "Song 1";
    mine += "Song 2";
    PremiumPlaylist copy(mine);
    std::cout << "copy:  "; copy.print();
    PremiumPlaylist other("Vibes", "Raian");
    other = mine;
    std::cout << "other: "; other.print();
}
