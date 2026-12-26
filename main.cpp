#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <clocale>
#include <ncurses.h>
#include <font.h>
#include <algorithm>

std::string mmss(int s)
{
    char buf[16];
    std::snprintf(buf, sizeof buf, "%02d:%02d", s / 60, s % 60);
    return buf;
}

void draw_big(const std::string &text)
{
    const int top = LINES / 2 - 2;
    int x = (COLS - (static_cast<int>(text.size()) * 8 - 2)) / 2;
    for (char ch : text)
    {
        const int g = ch == ':' ? 10 : ch - '0';
        for (int row = 0; row < 5; ++row)
        {
            for (int col = 0; col < 3; ++col)
            {
                if (GLYPHS[g][row][col] != '#')
                    continue;
                const auto style = A_REVERSE | COLOR_PAIR(ch == ':' ? 2 : 1);
                attron(style);
                mvaddstr(top + row, x + col * 2, "  ");
                attroff(style);
            }
        }
        x += 8;
    }
}

void draw_circles(int done, int total)
{
    for (int i = 0; i < 5; ++i)
    {
        const double fill = std::clamp(5.0 * done / total - i, 0.0, 1.0);
        const int pair = 3 + static_cast<int>(fill * 4);
        attron(COLOR_PAIR(pair));
        mvaddstr(LINES / 2 + 6, COLS / 2 - 4 + i * 2, "●");
        attroff(COLOR_PAIR(pair));
    }
}

void draw(const std::string &label, int secs, bool paused)
{
    const std::string time = mmss(secs);
    erase();
    mvaddstr(1, 2, label.c_str());
    const int len = static_cast<int>(time.size());
    if (COLS >= len * 8 && LINES >= 18)
        draw_big(time);
    else
        mvaddstr(LINES / 2, (COLS - len) / 2, time.c_str());
    if (paused)
        mvaddstr(LINES / 2 + 4, (COLS - 6) / 2, "paused");
    mvaddstr(LINES - 2, (COLS - 39) / 2, "space pause · r reset · k skip · q quit");
    refresh();
}

bool countdown(const std::string &label, int secs)
{
    using clock = std::chrono::steady_clock;
    clock::duration left = std::chrono::seconds(secs);
    auto last = clock::now();
    bool paused = false;

    while (left.count() > 0)
    {
        const auto now = clock::now();
        if (!paused)
            left -= now - last;
        last = now;

        const auto shown = std::chrono::duration_cast<std::chrono::seconds>(
            left + std::chrono::milliseconds(999));
        draw(label, static_cast<int>(shown.count()), paused);

        const int key = getch();
        if (key == 'q')
            return false;
        if (key == ' ')
            paused = !paused;
        if (key == 'r')
            left = std::chrono::seconds(secs);
        if (key == 'k')
            return true;
        napms(50);
    }
    beep();
    return true;
}

struct Config
{
    int work = 25, rest = 5, cycles = 5;
};

bool number(const char *s, int &out)
{
    char *end;
    const long v = std::strtol(s, &end, 10);
    if (*s == '\0' || *end != '\0' || v < 1 || v > 999)
        return false;
    out = static_cast<int>(v);
    return true;
}

bool parse(int argc, char **argv, Config &cfg)
{
    for (int i = 1; i < argc; ++i)
    {
        const std::string a = argv[i];
        int *target = &cfg.work;
        if (a == "--work" || a == "--break" || a == "--cycles")
        {
            if (a == "--break")
                target = &cfg.rest;
            if (a == "--cycles")
                target = &cfg.cycles;
            if (++i == argc)
                return false;
        }
        if (!number(argv[i], *target))
            return false;
    }
    return true;
}

int main(int argc, char **argv)
{
    Config cfg;
    if (!parse(argc, argv, cfg))
    {
        std::cout << "usage: pomo [minutes] [--work N] [--break N] [--cycles N]\n";
        return 1;
    }
    std::setlocale(LC_ALL, "");
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);
    start_color();
    use_default_colors();
    init_pair(1, COLORS >= 256 ? 252 : COLOR_WHITE, -1);
    init_pair(2, COLORS >= 256 ? 242 : COLOR_WHITE, -1);
    const int shades[5] = {238, 241, 245, 249, 255};
    for (int i = 0; i < 5; ++i)
        init_pair(3 + i, COLORS >= 256 ? shades[i] : COLOR_WHITE, -1);
    const int rest = cfg.rest * 60;
    for (int i = 1; i <= cfg.cycles; ++i)
    {
        const std::string n = std::to_string(i) + "/" + std::to_string(cfg.cycles);
        if (!countdown("work " + n, cfg.work * 60))
            break;
        if (!countdown("break " + n, i % 3 == 0 ? rest * 3 / 2 : rest))
            break;
    }
    endwin();
}