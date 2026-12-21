#include "core/saves/save_recovery.h"

#include <cstdint>
#include <cstdio>

#include "core/io/file_io.h"
#include "core/saves/save_probe.h"

namespace pktool::saves {

namespace {

// Contents of the first of `candidates` that is a valid save; false if none.
bool loadFirstValid(const std::vector<std::string>& candidates, std::vector<uint8_t>& data) {
    for (const std::string& path : candidates) {
        SaveSummary summary;
        if (probeSaveFull(path, summary) && io::readFile(path, data)) return true;
    }
    return false;
}

}  // namespace

std::vector<Recovered> recoverMissingSaves(const std::string& root, int maxDepth, const std::string& backupDir) {
    std::vector<Recovered> recovered;
    for (const std::string& tmp : io::findFiles(root, maxDepth, ".sav.tmp")) {
        const std::string path = tmp.substr(0, tmp.size() - 4);
        if (io::fileExists(path)) continue;  // the save is there: the .tmp is just a leftover
        std::vector<uint8_t> data;
        bool fromBackup = false;
        if (!loadFirstValid({tmp}, data)) {
            if (!loadFirstValid(io::listBackups(path, backupDir), data)) continue;
            fromBackup = true;
        }
        // Not through the .tmp again: it may be the broken part.
        if (io::safeWriteFile(path, data) != io::WriteResult::Ok) continue;
        std::remove(tmp.c_str());
        recovered.push_back({path, fromBackup});
    }
    return recovered;
}

}  // namespace pktool::saves
