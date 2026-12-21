// A save lost to an interrupted write (a .tmp but no .sav) is put back at startup.

#include <cstdlib>
#include <string>
#include <vector>

#include "core/io/file_io.h"
#include "core/saves/save_recovery.h"
#include "tests/fake_saves.h"
#include "tests/test.h"

using namespace pktool;

namespace {
std::string makeDir() {
    char pattern[] = "/tmp/pktool-recover-XXXXXX";
    return mkdtemp(pattern);
}
}  // namespace

TEST(recovery_restores_a_missing_save_from_its_tmp) {
    std::string dir = makeDir();
    std::string path = io::joinPath(dir, "Platinum.sav");
    std::vector<uint8_t> save = fake::blankGen4(fake::kPt);
    CHECK(io::safeWriteFile(path + ".tmp", save) == io::WriteResult::Ok);
    std::vector<saves::Recovered> done = saves::recoverMissingSaves(dir, 1, io::joinPath(dir, "backups"));
    CHECK_EQ(done.size(), 1u);
    CHECK(!done[0].fromBackup);
    std::vector<uint8_t> read;
    CHECK(io::readFile(path, read));
    CHECK(read == save);
    CHECK(!io::fileExists(path + ".tmp"));
}

TEST(recovery_falls_back_to_the_latest_backup) {
    std::string dir = makeDir();
    std::string path = io::joinPath(dir, "Platinum.sav");
    std::string backups = io::joinPath(dir, "backups");
    std::vector<uint8_t> save = fake::blankGen4(fake::kPt);
    CHECK(io::safeWriteFile(path, save) == io::WriteResult::Ok);
    CHECK(!io::createBackup(path, backups).empty());
    CHECK(std::remove(path.c_str()) == 0);
    CHECK(io::safeWriteFile(path + ".tmp", std::vector<uint8_t>(100, 0x77)) == io::WriteResult::Ok);  // broken
    std::vector<saves::Recovered> done = saves::recoverMissingSaves(dir, 1, backups);
    CHECK_EQ(done.size(), 1u);
    CHECK(done[0].fromBackup);
    std::vector<uint8_t> read;
    CHECK(io::readFile(path, read));
    CHECK(read == save);
}

TEST(recovery_leaves_alone_a_tmp_next_to_an_existing_save) {
    std::string dir = makeDir();
    std::string path = io::joinPath(dir, "Platinum.sav");
    std::vector<uint8_t> save = fake::blankGen4(fake::kPt);
    CHECK(io::safeWriteFile(path, save) == io::WriteResult::Ok);
    CHECK(io::safeWriteFile(path + ".tmp", save) == io::WriteResult::Ok);
    CHECK(saves::recoverMissingSaves(dir, 1, io::joinPath(dir, "backups")).empty());
    CHECK(io::fileExists(path));
}
