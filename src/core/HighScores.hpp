#pragma once

#include <iosfwd>
#include <string>
#include <vector>

namespace horace {

struct ScoreEntry {
    std::string name;
    int score = 0;
    int runs = 0;
};

class HighScores {
public:
    static constexpr size_t kMaxEntries = 10;
    static constexpr size_t kMaxNameLength = 8;

    const std::vector<ScoreEntry>& entries() const { return entries_; }
    bool empty() const { return entries_.empty(); }

    bool qualifies(int score) const;
    int rankFor(int score) const;

    int add(ScoreEntry entry);

    void clear() { entries_.clear(); }

    void write(std::ostream& out) const;
    void read(std::istream& in);
    bool save(const std::string& path) const;
    bool load(const std::string& path);

    static std::string sanitizeName(const std::string& name);

private:
    std::vector<ScoreEntry> entries_;
};

namespace utf8 {
size_t length(const std::string& s);
void append(std::string& s, char32_t codepoint);
void popBack(std::string& s);
}

}
