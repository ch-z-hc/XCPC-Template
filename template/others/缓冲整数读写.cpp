/*
基于 fread / fwrite 的整数与字符串快速读写，勿与 cin / cout 混用。
交互题需调用 flush()；析构时自动刷新缓冲。
*/

struct FastInput {
    FILE *file;
    char buf[1 << 16];
    int pos = 0, len = 0;
    FastInput(FILE *f = stdin) : file(f) {}

    int get() {
        if (pos == len) {
            len = int(fread(buf, 1, sizeof(buf), file));
            pos = 0;
            if (!len) return EOF;
        }
        return (unsigned char)buf[pos ++];
    }

    int next() {
        int c = get();
        while (c != EOF && c <= ' ') c = get();
        return c;
    }

    template < class T > bool read(T &x) {
        int c = next();
        bool neg = c == '-';
        if (neg || c == '+') c = get();
        if (c < '0' || c > '9') return 0;
        x = 0;
        do {
            int d = c - '0';
            x = neg ? x * 10 - d : x * 10 + d;
            c = get();
        } while ('0' <= c && c <= '9');
        return 1;
    }

    bool read(string &s) {
        s.clear();
        for (int c = next(); c > ' '; c = get()) s += char(c);
        return !s.empty();
    }
};

struct FastOutput {
    FILE *file;
    char buf[1 << 16];
    int pos = 0;
    FastOutput(FILE *f = stdout) : file(f) {}
    ~FastOutput() { flush(); }

    void dump() {
        if (pos) fwrite(buf, 1, pos, file), pos = 0;
    }
    void flush() {
        dump(); fflush(file);
    }
    void put(char c) {
        if (pos == int(sizeof(buf))) dump();
        buf[pos ++] = c;
    }
    void write(const string &s) { for (char c : s) put(c); }
    void write(const char *s) { while (*s) put(*s ++); }
    void write(char *s) { write((const char *)s); }
    template < class T > void write(T x) {
        if (x < 0) put('-');
        char s[sizeof(T) * 3 + 1];
        int n = 0;
        do {
            s[n ++] = char('0' + abs(int(x % 10)));
            x /= 10;
        } while (x);
        while (n) put(s[-- n]);
    }
    template < class T > void writeln(const T &x) { write(x); put('\n'); }
};

/*
FastInput in; FastOutput out;
ll x; string word;
if (in.read(x) && in.read(word)) {
    out.writeln(x); out.writeln(word);
}
*/
