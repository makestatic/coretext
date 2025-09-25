#include "editor.hh"
#include "core.hh"
#include <termios.h>
#include <unistd.h>

Editor::Editor(int argc, char **argv)
{
        if (argc < 2) {
                fprintf(stderr, "Usage: %s <file>\n", argv[0]);
                exit(1);
        }
        m_args.argc = argc;
        m_args.argv = argv;

        initscr();
        raw();
        noecho();
        keypad(stdscr, TRUE);

        struct termios tio;
        tcgetattr(STDIN_FILENO, &tio);
        tio.c_iflag &=
                (unsigned int)~IXON; // disable Ctrl-S and Ctrl-Q flow control
        tcsetattr(STDIN_FILENO, TCSANOW, &tio);
}

Editor::~Editor()
{
        if (m_file)
                fclose(m_file);
        endwin();
}

void Editor::load_file()
{
        m_file = fopen(m_args.argv[1], "r+");
        if (!m_file)
                m_file = fopen(m_args.argv[1], "w+");
        if (!m_file) {
                perror("open file");
                exit(1);
        }

        char buf[4096];
        std::vector<std::string> lines;
        while (fgets(buf, sizeof(buf), m_file)) {
                std::string line(buf);
                if (!line.empty() && line.back() == '\n')
                        line.pop_back();
                lines.push_back(line);
        }
        if (lines.empty())
                lines.push_back("");
        // rebuild buffer
        for (auto &l : lines) {
                for (char c : l)
                        m_buffer.insert_char(c);
                m_buffer.insert_char('\n');
        }
}

void Editor::save_file()
{
        if (!m_file)
                return;
        rewind(m_file);
        ftruncate(fileno(m_file), 0);
        for (auto &line : m_buffer.lines())
                fprintf(m_file, "%s\n", line.c_str());
        fflush(m_file);

        mvprintw(0, 0, "File saved.");
        refresh();
        sleep(1);
}

void Editor::render()
{
        erase();
        int rows, cols;
        getmaxyx(stdscr, rows, cols);

        for (int i = 0; i < rows - 1 && i < (int)m_buffer.lines().size(); i++) {
                mvprintw(i + 1, 0, "%.*s", cols,
                         m_buffer.lines()[(size_t)i].c_str());
        }
        mvprintw(0, cols - 10, "%d:%d", m_buffer.row() + 1, m_buffer.col());
        move(m_buffer.row() + 1, m_buffer.col());
        refresh();
}

void Editor::run()
{
        load_file();
        render();

        int ch;
        while ((ch = getch()) != 3) { // Ctrl-C
                switch (ch) {
                case 19:
                        save_file();
                        break; // Ctrl-S
                case 8:
                case 127:
                case KEY_BACKSPACE:
                        m_buffer.delete_char();
                        break;
                case '\n':
                        m_buffer.insert_char('\n');
                        break;
                case KEY_LEFT:
                        m_buffer.set_cursor_position(m_buffer.row(),
                                                     m_buffer.col() - 1);
                        break;
                case KEY_RIGHT:
                        m_buffer.set_cursor_position(m_buffer.row(),
                                                     m_buffer.col() + 1);
                        break;
                case KEY_UP:
                        m_buffer.set_cursor_position(m_buffer.row() - 1,
                                                     m_buffer.col());
                        break;
                case KEY_DOWN:
                        m_buffer.set_cursor_position(m_buffer.row() + 1,
                                                     m_buffer.col());
                        break;
                default:
                        // range of printables asciis characters
                        if (ch >= 32 && ch <= 126)
                                m_buffer.insert_char((char)ch);
                        break;
                }
                render();
        }
}
