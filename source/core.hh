#pragma once
#include <string>
#include <vector>

class Text {
    public:
        Text();

        /*
   * insert a character at the current cursor position
   */
        void insert_char(char c);
        /*
   * delete a character at the current cursor position
   * if char == '\n', delete the line
   */
        void delete_char();

        /*
   * getter for editor buffer
   */
        const std::vector<std::string> &lines() const
        {
                return m_lines;
        }
        /*
   * getter for cursor position
   */
        int row() const
        {
                return m_row;
        }
        int col() const
        {
                return m_col;
        }

        /*
   * set the cursor position at (row, col)
   */
        void set_cursor_position(int row, int col);

    private:
        std::vector<std::string> m_lines;
        int m_row{};
        int m_col{};
};
