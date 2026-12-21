#pragma once

#include <string>
#include <vector>

// Finding saves that an interrupted or lost write left behind.
//
// A save is written as <save>.tmp and then swapped in. If the card never got
// the swap (power cut, flashcart cache not flushed), the folder holds
// "<save>.tmp" but no "<save>". recoverMissingSaves() puts such a save back
// from the .tmp when it is a valid save, otherwise from the newest valid
// backup of it, and removes the .tmp.
namespace pktool::saves {

struct Recovered {
    std::string path;     // the save that was put back
    bool fromBackup = false;  // false: it came from the .tmp
};

// Looks up to `maxDepth` folders below `root`; backups are searched in `backupDir`.
std::vector<Recovered> recoverMissingSaves(const std::string& root, int maxDepth, const std::string& backupDir);

}  // namespace pktool::saves
