#include <iostream>
#include <string>
#include <thread>
#include <chrono>

void sleepFor(int ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

namespace term {

    void printAt(int x, int y, std::string text) {
        std::string print = "\033[";
        print += std::to_string(y);
        print += ";";
        print += std::to_string(x);
        print += "H";
        print += text;

        std::cout << print << std::flush;
    }

    void printAt(int x, int y, char c) {
        std::string print = "\033[";
        print += std::to_string(y);
        print += ";";
        print += std::to_string(x);
        print += "H";
        print += c;

        std::cout << print << std::flush;
    }

    void cursor(bool visible) {
        std::cout << "\033[?25" << (char) (visible ? 'h' : 'l');
    }

    void clear() {
        std::cout << "\033[2J";
    }

    void drawBox(int x, int y, int w, int h) {
        term::printAt(x + 1, y, std::string(w - 2, '-'));
        term::printAt(x + 1, (y++) + h - 1, std::string(w - 2, '-'));;

        int sy = y;
        for(; y < sy + h - 2; y++) {
            std::string box = "|";
            box += std::string(w - 2, ' ');
            box += "|";
            
            term::printAt(x, y, box);
        }
    }

    void variableTyper(int x, int y, const char *text) {
        char c = '\0';
        int i = 0;

        while((c = text[i++]) != '\0') {
            if(c == '*') {
                char delayc[5] = {text[i++], text[i++], text[i++], text[i++], 0};
                int delay = atoi(delayc);
                sleepFor(delay);

                continue;
            }

            term::printAt(x++, y, c);
        }
    }

    void constantTyper(int x, int y, const char *text, int delay) {
        char c = '\0';
        int i = 0;

        while((c = text[i++]) != '\0') {
            if(c == '*') {
                char delayc[5] = {text[i++], text[i++], text[i++], text[i++], 0};
                int delay = atoi(delayc);
                sleepFor(delay);

                continue;
            }
            
            term::printAt(x++, y, c);
            sleepFor(delay);
        }
    }

};

class typerInstance {
protected:
    int sx, sy;
    int ex, ey;

    int ct_delay = 75;

    int x = 2;
    int y = 2;
public: 
    typerInstance(int x, int y, int w, int h) {
        sx = x + 1, sy = y + 1;
        ex = x + w - 2, ey = y + h - 2;

        term::drawBox(x, y, w, h);
    }

    typerInstance(int x, int y, int w, int h, int ct) {
        sx = x + 1, sy = y + 1;
        ex = x + w - 2, ey = y + h - 2;

        
        if(ct != -1) {
            ct_delay = ct;
            term::drawBox(x, y, w, h);
        }
    }

    void clearArea() {
        term::cursor(false);

        for(int i = sy; i <= ey; i++) {
            term::printAt(sx, i, std::string(ex - sx, ' '));
        }

        term::cursor(true);
    }

    void parser(const char *line) {
        if(line[0] == '&') {
            term::constantTyper(sx, y, &line[1], this->ct_delay);
            y++;
        } else if(line[0] == '#') {
            char delayc[5] = {line[1], line[2], line[3], line[4], 0};
            int delay = atoi(delayc);

            sleepFor(std::max(1, delay - 180));
            y = ey+1;
        } else {
            term::variableTyper(sx, y, line);
            y++;
        }

        if(y > ey) {
            y = sy;
            sleepFor(180);
            this->clearArea();
        }
    }
};