#include "core.hh"

Text::Text()
{
        m_lines.push_back(""); // cant risks opens empty
}

void Text::insert_char(char c)
{
        if (c == '\n') {
                std::string remainder =
                        m_lines[(size_t)m_row].substr((size_t)m_col);
                m_lines[(size_t)m_row] =
                        m_lines[(size_t)m_row].substr(0, (size_t)m_col);
                m_lines.insert(m_lines.begin() + m_row + 1, remainder);
                m_row++;
                m_col = 0;
        } else {
                m_lines[(size_t)m_row].insert((size_t)m_col, 1, c);
                m_col++;
        }
}

void Text::delete_char()
{
        if (m_col > 0) {
                m_col--;
                m_lines[(size_t)m_row].erase((size_t)m_col, 1);
        } else if (m_row > 0) {
                m_col = (int)m_lines[(size_t)m_row - 1].size();
                m_lines[(size_t)m_row - 1] += m_lines[(size_t)m_row];
                m_lines.erase(m_lines.begin() + m_row);
                m_row--;
        }
}

void Text::set_cursor_position(int row, int col)
{
        if (row >= 0 && row < (int)m_lines.size())
                m_row = row;
        if (col >= 0 && col <= (int)m_lines[(size_t)m_row].size())
                m_col = col;
}

