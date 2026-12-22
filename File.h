#ifndef FILE_EXPLORER_FILE_H
#define FILE_EXPLORER_FILE_H

#include <filesystem>
#include <string>
#include <vector>
#include <algorithm>
#include <utility>

using namespace std::filesystem;

enum files {
    NONFOLDER,
    FOLDER,
    NOEXIST
};


class FileExplo {
public:
    FileExplo(const std::string& start);

    void go_parent();
    void go_into(const std::string&);
    void go_into(const int&);
    void update_contents();
    std::vector<std::string>& show_contents();
    bool exist(const std::string&);
    std::pair<files, path> folder(const std::string&);
    std::string currentPath();
    void create_file(const std::string&);
    void delete_file(const std::string&);
    void delete_file(const int&);
private:
    std::vector<std::string> contents;
    path currPath = current_path();
    path parentPath = currPath.parent_path();
    directory_entry dirEnt{current_path()};
    directory_iterator it{current_path()};
    file_status stat;
};


#endif //FILE_EXPLORER_FILE_H
