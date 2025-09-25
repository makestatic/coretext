#include "../source/core.hh"
#include <cassert>

int main()
{
        Text buf;
        buf.insert_char('h');
        buf.insert_char('i');
        buf.insert_char('\n');
        buf.insert_char('x');

        assert(buf.lines().size() == 2);
        assert(buf.lines()[0] == "hi");
        assert(buf.lines()[1] == "x");

        buf.delete_char(); // delete 'x'
        assert(buf.lines()[1].empty());

        return 0;
}
