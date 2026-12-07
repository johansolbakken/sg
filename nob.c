#include <stdlib.h>

#define NOB_IMPLEMENTATION
#include "nob.h"

#define BUILD_FOLDER "build/"
#define SRC_FOLDER   "src/"

int main(int argc, char **argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);

    if (!nob_mkdir_if_not_exists(BUILD_FOLDER)) {
        return 1;
    }

    const char *cxx = getenv("CXX");
    if (!cxx || !*cxx) {
        cxx = "c++";
    }

    bool debug = false;
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--debug") == 0) {
            debug = true;
        }
    }

    Nob_Cmd cmd = {0};
    nob_cmd_append(&cmd, cxx,
                   "-Wall", "-Wextra",
                   "-std=c++23",
                   "-o", BUILD_FOLDER"sg",
                   SRC_FOLDER"main.cpp");

    if (debug) {
        nob_cmd_append(&cmd, "-g");
    } else {
        nob_cmd_append(&cmd, "-O3");
    }

    if (!nob_cmd_run(&cmd)) {
        return 1;
    }

    return 0;
}
