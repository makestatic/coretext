#pragma once
#include "core.hh"
#include <cstdio>
#include <ncurses.h>

class Editor {
    public:
        Editor(int argc, char **argv);
        ~Editor();

        /*
     * editor main loop
     */
        void run();

    private:
        FILE *m_file = nullptr;
        Text m_buffer;

        struct Args {
                int argc;
                char **argv;
        } m_args;

        // IO functions
        void load_file();
        void save_file();
        // terminal renderer
        void render();
};
