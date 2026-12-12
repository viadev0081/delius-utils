#include "./lib.hpp"

// ---------------------------------------------------------------------------
// Small UTF-8 helpers: we count terminal cells instead of bytes so that
// Cyrillic / other multibyte text is not cut in the middle of a character.
// ---------------------------------------------------------------------------
namespace utf8_helpers {
    int utf8Len(unsigned char c)
    {
        if (c < 0x80) {
            return 1;
        }

        if ((c >> 5) == 0x06) {
            return 2;
        }

        if ((c >> 4) == 0x0E) {
            return 3;
        }

        if ((c >> 3) == 0x1E) {
            return 4;
        }

        return 1;
    }

    int charWidth(
        const string &s,
        size_t i,
        int len
    ) {
        wchar_t wc = 0;
        mbstate_t st;
        memset(&st, 0, sizeof(st));
        size_t n = mbrtowc(&wc, s.c_str() + i, len, &st);

        if (n == (size_t)-1 || n == (size_t)-2) {
            return 1;
        }

        int w = wcwidth(wc);
        return w < 0 ? 1 : w;
    }

    int textWidth(const string &s)
    {
        int width = 0;
        for (size_t i = 0; i < s.size();) {
            int len = utf8Len((unsigned char)s[i]);

            if (i + len > s.size()) {
                len = 1;
            }

            width += charWidth(s, i, len);
            i += len;
        }
        return width;
    }

    string fitText(const string &s, int width)
    {
        if (width <= 0) {
            return "";
        }

        string out;
        int col = 0;
        for (size_t i = 0; i < s.size();) {
            int len = utf8Len((unsigned char)s[i]);

            if (i + len > s.size()) {
                len = 1;
            }

            int w = charWidth(s, i, len);

            if (col + w > width) {
                break;
            }

            out.append(s, i, len);
            col += w;
            i += len;
        }
        return out;
    }

    string padRight(const string &s, int width)
    {
        string t = fitText(s, width);
        int w = textWidth(t);
        if (w < width) {
            t.append(width - w, ' ');
        }
        return t;
    }

    string padLeft(const string &s, int width)
    {
        string t = fitText(s, width);
        int w = textWidth(t);
        if (w < width) {
            return string(width - w, ' ') + t;
        }
        return t;
    }

    string twoCols(
        const string &left,
        const string &right,
        int width
    ) {
        if (width <= 0) {
            return "";
        }

        string l = left;
        string r = fitText(right, width);
        int lw = textWidth(l);
        int rw = textWidth(r);
        int space = width - lw - rw;

        if (space < 0) {
            l = fitText(l, max(0, width - rw - 1));
            lw = textWidth(l);
            space = width - lw - rw;
        }

        if (space < 0) {
            space = 0;
        }

        return l + string(space, ' ') + r;
    }

    string repeatText(
        const string &unit,
        int count
    ) {
        string out;
        for (int i = 0; i < count; ++i) {
            out += unit;
        }
        return out;
    }

    string codepointToUtf8(unsigned int cp)
    {
        string out;

        if (cp <= 0x7F) {
            out.push_back((char)cp);
        }
        else if (cp <= 0x7FF) {
            out.push_back((char)(0xC0 | (cp >> 6)));
            out.push_back((char)(0x80 | (cp & 0x3F)));
        }
        else if (cp <= 0xFFFF) {
            out.push_back((char)(0xE0 | (cp >> 12)));
            out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back((char)(0x80 | (cp & 0x3F)));
        }
        else if (cp <= 0x10FFFF) {
            out.push_back((char)(0xF0 | (cp >> 18)));
            out.push_back((char)(0x80 | ((cp >> 12) & 0x3F)));
            out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back((char)(0x80 | (cp & 0x3F)));
        }

        return out;
    }

    void popUtf8(string &s)
    {
        if (s.empty()) {
            return;
        }

        size_t i = s.size() - 1;
        while (i > 0 && ((unsigned char)s[i] & 0xC0) == 0x80) {
            --i;
        }
        s.erase(i);
    }

    string trim(const string &s)
    {
        size_t begin = 0;
        size_t end = s.size();

        while (begin < end && isspace((unsigned char)s[begin])) {
            ++begin;
        }

        while (end > begin && isspace((unsigned char)s[end - 1])) {
            --end;
        }

        return s.substr(begin, end - begin);
    }

    string lowerText(const string &s)
    {
        string out;
        mbstate_t inState;
        memset(&inState, 0, sizeof(inState));

        size_t i = 0;
        while (i < s.size()) {
            wchar_t wc = 0;
            size_t n = mbrtowc(
                &wc,
                s.c_str() + i,
                s.size() - i,
                &inState
            );

            if (n == (size_t)-1 || n == (size_t)-2 || n == 0) {
                out.push_back(s[i]);
                ++i;
                memset(&inState, 0, sizeof(inState));
                continue;
            }

            wchar_t lower = (wchar_t)towlower((wint_t)wc);
            char buf[MB_LEN_MAX];
            mbstate_t outState;
            memset(&outState, 0, sizeof(outState));
            size_t m = wcrtomb(buf, lower, &outState);

            if (m == (size_t)-1) {
                out.append(s, i, n);
            }
            else {
                out.append(buf, m);
            }

            i += n;
        }

        return out;
    }

    bool containsText(
        const string &haystack,
        const string &needle
    ) {
        if (needle.empty()) {
            return true;
        }

        return lowerText(haystack).find(lowerText(needle)) != string::npos;
    }

    void wrapLine(
        const string &line,
        int width,
        vector<string> &out
    ) {
        if (width < 1) {
            width = 1;
        }

        string cur;
        int col = 0;

        auto flush = [&]() {
            out.push_back(cur);
            cur.clear();
            col = 0;
        };

        for (size_t i = 0; i < line.size();) {
            unsigned char c = (unsigned char)line[i];

            if (c == '\t') {
                int spaces = 8 - (col % 8);
                while (spaces-- > 0) {
                    if (col >= width) {
                        flush();
                    }
                    cur.push_back(' ');
                    ++col;
                }
                ++i;
                continue;
            }

            int len = utf8Len(c);

            if (i + len > line.size()) {
                len = 1;
            }

            int w = charWidth(line, i, len);

            if (w < 1) {
                w = 1;
            }

            if (col > 0 && col + w > width) {
                flush();
            }

            cur.append(line, i, len);
            col += w;
            i += len;
        }

        out.push_back(cur);
    }

    // Remove ANSI escape sequences (colors, cursor movement, OSC titles) and
    // stray control characters, so the output stays readable inside ncurses.
    string stripAnsi(const string &in)
    {
        string out;
        out.reserve(in.size());
        for (size_t i = 0; i < in.size();) {
            unsigned char c = (unsigned char)in[i];
            if (c == 0x1b && i + 1 < in.size()) {
                char n = in[i + 1];
                if (n == '[') {                       // CSI ... final byte
                    i += 2;
                    while (i < in.size()) {
                        unsigned char f = (unsigned char)in[i++];
                        if (f >= 0x40 && f <= 0x7e) {
                            break;
                        }
                    }
                    continue;
                }
                if (n == ']') {                       // OSC ... BEL or ESC '\'
                    i += 2;
                    while (i < in.size()) {
                        if (in[i] == '\a') {
                            ++i;
                            break;
                        }

                        if (in[i] == 0x1b && i + 1 < in.size() && in[i + 1] == '\\') {
                            i += 2;
                            break;
                        }
                        ++i;
                    }
                    continue;
                }
                i += 2;                               // other two-byte escape
                continue;
            }
            if (c == '\t') {
                out.push_back('\t');
                ++i;
                continue;
            }
            if (c < 0x20 || c == 0x7f) {              // drop control chars
                ++i;
                continue;
            }
            out.push_back((char)c);
            ++i;
        }
        return out;
    }

}
