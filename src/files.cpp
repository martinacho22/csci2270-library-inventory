#include "files.h"
#include "csv.h"
#include <cstdio>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>

namespace library {
namespace {

struct FileCloser {
    void operator()(std::FILE* file) const { std::fclose(file); }
};

void writeNewFile(const std::string& path, const std::string& contents) {
    // Exclusive creation refuses existing files, including symbolic links.
    std::unique_ptr<std::FILE, FileCloser> file(std::fopen(path.c_str(), "wx"));
    if (!file) throw std::runtime_error("Cannot create new file (path may already exist): " + path);
    if (std::fwrite(contents.data(), 1, contents.size(), file.get()) != contents.size())
        throw std::runtime_error("Write failed; partial export may remain: " + path);
    if (std::fclose(file.release()) != 0)
        throw std::runtime_error("Close failed; partial export may remain: " + path);
}

}  // namespace

Inventory loadFile(const std::string& path) {
    std::ifstream input(path);
    if (!input) throw std::runtime_error("Cannot open input file: " + path);
    return loadCsv(input);
}

void exportNewFile(const Inventory& books, const std::string& path) {
    std::ostringstream output;
    writeCsv(books, output);
    writeNewFile(path, output.str());
}

}  // namespace library
