#include "filesystem/FileSystemManager.hpp"
#include <iostream>

int main() {
    fsim::FileSystemManager fs;

    fs.createDirectory("/home");
    fs.createDirectory("/home/user");
    fs.createDirectory("/empty");

    fs.createFile("/readme.txt", 200);
    fs.createFile("/home/report.txt", 500);
    fs.createFile("/home/user/notes.txt", 100);

    fs.createSymlink("/home/link", "/readme.txt");

    std::cout << "=== Depth ===\n";
    std::cout << fs.maxDepth("/") << '\n';
    std::cout << fs.maxDepth("/home") << '\n';
    std::cout << fs.maxDepth("/empty") << '\n';

    std::cout << "\n=== Search ===\n";
    std::cout << std::boolalpha;
    std::cout << fs.containsFile("/", "notes.txt") << '\n';
    std::cout << fs.containsFile("/home", "readme.txt") << '\n';
    std::cout << fs.containsFile("/", "user") << '\n';
    std::cout << fs.containsFile("/", "link") << '\n';

    std::cout << "\n=== Sort by name ===\n";
    fs.printFiles("/", fsim::SortCriteria::Name);

    std::cout << "\n=== Sort by size ===\n";
    fs.printFiles("/", fsim::SortCriteria::Size);

    std::cout << "\n=== Relative paths ===\n";
    fs.printFiles("/home");

    return 0;
}
