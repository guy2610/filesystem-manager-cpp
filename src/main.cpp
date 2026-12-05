#include "filesystem/FileSystemManager.hpp"
#include "filesystem/File.hpp"

#include <cassert>
#include <iostream>
#include <stdexcept>

int main() {
    fsim::FileSystemManager fs;

    fs.createDirectory("/home");
    fs.createDirectory("/home/user");
    fs.createFile("/home/user/notes.txt", 1024);

    // 1. Remove and restore a file.
    auto* original = fs.find("/home/user/notes.txt");
    auto fileId = fs.remove("/home/user/notes.txt");

    assert(!fs.containsFile("/", "notes.txt"));

    fs.restore(fileId);

    assert(fs.find("/home/user/notes.txt") == original);
    std::cout << "PASS: File removal and restore\n";

    // 2. Restore a complete directory subtree.
    auto dirId = fs.remove("/home/user");

    assert(!fs.containsFile("/", "notes.txt"));

    fs.restore(dirId);

    assert(fs.containsFile("/", "notes.txt"));
    std::cout << "PASS: Directory subtree restore\n";

    // 3. Restore failure must preserve ownership.
    auto conflictId = fs.remove("/home/user/notes.txt");

    fs.createFile("/home/user/notes.txt", 2048);

    bool rejected = false;

    try {
        fs.restore(conflictId);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }

    assert(rejected);

    auto duplicateId = fs.remove("/home/user/notes.txt");
    fs.permanentlyRemove(duplicateId);

    fs.restore(conflictId);

    auto* restored = dynamic_cast<fsim::File*>(
        fs.find("/home/user/notes.txt")
    );

    assert(restored != nullptr);
    assert(restored->size() == 1024);
    assert(restored == original);

    std::cout << "PASS: Ownership preserved after failed restore\n";

    // 4. Permanent deletion.
    auto permanentId = fs.remove("/home/user/notes.txt");

    fs.permanentlyRemove(permanentId);

    rejected = false;

    try {
        fs.restore(permanentId);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }

    assert(rejected);
    std::cout << "PASS: Permanent removal\n";

    // 5. Empty recycle bin.
    fs.createFile("/home/a.txt", 100);
    fs.createFile("/home/b.txt", 200);

    auto aId = fs.remove("/home/a.txt");
    auto bId = fs.remove("/home/b.txt");

    fs.emptyRecycleBin();

    for (auto id : {aId, bId}) {
        rejected = false;

        try {
            fs.restore(id);
        } catch (const std::invalid_argument&) {
            rejected = true;
        }

        assert(rejected);
    }

    std::cout << "PASS: Empty recycle bin\n";
    std::cout << "\nAll smoke tests passed\n";

    return 0;
}
