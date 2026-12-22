#include "File.h"
#include <fstream>

FileExplo::FileExplo(const std::string& s) {
    currPath = s;
    parentPath = currPath.parent_path();
    for (const auto& file : it) {
        path file_path = file;
        std::string file_string = file_path;
        contents.push_back(file_string.substr(std::string(file_path.parent_path()).size() + 1));
    }
}

std::vector<std::string>& FileExplo::show_contents() {
    return contents;
}

void FileExplo::update_contents() {
    it = directory_iterator(currPath);
    dirEnt = directory_entry(currPath);
    contents.clear();
    for (const auto& file : it) {
        path file_path = file;
        std::string file_string = file_path;
        contents.push_back(file_string.substr(std::string(file_path.parent_path()).size() + 1));
    }
}

void FileExplo::go_parent() {
    currPath = currPath.parent_path();
    parentPath = currPath.parent_path();
    update_contents();
}

bool FileExplo::exist(const std::string& name) {
    return std::find(contents.begin(), contents.end(), name) != contents.end();
}

std::pair<files, path> FileExplo::folder(const std::string& name) {
    if (exist(name)) {
        std::string supposed = currPath;
        supposed += "/" + name;
        path tempo = supposed;
        if (is_directory(tempo))
            return std::make_pair(FOLDER, tempo);
        return std::make_pair(NONFOLDER, path());
    }
    return std::make_pair(NOEXIST, path());
}

void FileExplo::go_into(const std::string& folderName) {
    std::pair<files, path> check = folder(folderName);
    if (check.first == FOLDER) {
        parentPath = currPath;
        currPath = check.second;
        update_contents();
    }
}

void FileExplo::go_into(const int& selection) {
    if (contents.empty() || contents.size() <= selection) return;
    std::pair<files, path> check = folder(contents[selection]);
    if (check.first == FOLDER) {
        parentPath = currPath;
        currPath = check.second;
        update_contents();
    }
}

std::string FileExplo::currentPath() {
    return currPath;
}

void FileExplo::create_file(const std::string& fileCreated) {
    if (fileCreated.empty()) return;
    if (exist(fileCreated)) return;
    path p = currPath / path(fileCreated);
    std::ofstream o(p);
    o.close();
    update_contents();
}

void FileExplo::delete_file(const std::string& name) {
    if (!exist(name) || name.empty()) return;
    remove(path(currPath/path(name)));
    update_contents();
}

void FileExplo::delete_file(const int& index) {
    if (index >= contents.size()) return;
    if (!exist(contents[index]) || contents[index].empty()) return;
    remove(path(currPath/path(contents[index])));
    update_contents();
}