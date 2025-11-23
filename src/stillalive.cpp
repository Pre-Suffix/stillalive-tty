#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <thread>

#include "text.cpp"
#include "terminal.cpp"

void mainTyper() {
    typerInstance typer(1, 1, 39, 26);
    std::stringstream stream((char *) &__mainText[0]);

    std::string line;
    while(std::getline(stream, line, '\n'))
        typer.parser(line.c_str());
}

void creditsTyper() {
    typerInstance typer(40, 1, 40, 10, 67);
    std::stringstream stream((char *) &__creditsText[0]);

    std::string line;
    while(std::getline(stream, line, '\n'))
        typer.parser(line.c_str());
}

void artTyper() {
    typerInstance typer(39, 10, 43, 18, -1);
    std::stringstream stream((char *) &__artText[0]);

    std::string line;
    while(std::getline(stream, line, '\n'))
        typer.parser(line.c_str());
}

int main(int argc, char *argv[]) {

    /* Starting music */
    std::vector<std::thread> threads;
    threads.emplace_back(std::thread(std::system, "ffplay -i ./stillali.mp3 -nodisp -autoexit >/dev/null 2>&1"));

    /* Terminal setup */
    term::clear();
    threads.emplace_back(mainTyper);
    sleepFor(15);
    threads.emplace_back(creditsTyper);
    sleepFor(15);
    threads.emplace_back(artTyper);

    for(int i = 0; i < threads.size(); i++) threads[i].join();

    std::cout << "\033[?25h\033[1;1H\033[2J" << std::flush;

    return 0;
}