#include <music/resources.hpp>
#include <iostream>
#include <memory>
#include <utility>

void manual(bool stopEarly) {
    Song* song = createSong("Manual Song");
    if (stopEarly) return;
    delete song;
}

void managed(bool stopEarly) {
    std::unique_ptr<Song> song(createSong("Managed Song"));
    if (stopEarly) return;
}

int main() {
    std::cout << "--- Item 13: manual delete ---\n";
    manual(false);
    manual(true);

    std::cout << "\n--- Item 13: an object manages the resource ---\n";
    managed(true);

    std::cout << "\n--- Item 13: unique_ptr, one owner ---\n";
    std::unique_ptr<Song> p1 = std::make_unique<Song>("Unique Song");
    std::unique_ptr<Song> p3 = std::move(p1);
    std::cout << "p1 is " << (p1 ? "not null" : "null") << '\n';

    std::cout << "\n--- Item 13: shared_ptr, shared owners ---\n";
    std::shared_ptr<Song> s1 = std::make_shared<Song>("Shared Song");
    {
        std::shared_ptr<Song> s2 = s1;
        std::cout << "use_count = " << s1.use_count() << '\n';
    }
    std::cout << "use_count = " << s1.use_count() << '\n';

    std::cout << "\n--- Item 14: copying is prohibited ---\n";
    Speaker speaker{"Speaker", false};
    {
        Connection conn(&speaker);
#ifdef SHOW_BUGS
        Connection copy(conn);
#endif
    }

    std::cout << "\n--- Item 14: transfer ownership ---\n";
    {
        Connection first(&speaker);
        Connection second(std::move(first));
    }

    std::cout << "\n--- Item 14: reference counting ---\n";
    {
        SharedConnection a(&speaker);
        SharedConnection b(a);
        std::cout << "copies: " << a.useCount() << '\n';
    }
}
