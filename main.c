#include "cli.h"
#include <stdio.h>

int main(int argc, char* argv[]) {
    addFlag("-o", "--output-file", "out", "Output File Name", false, false);
    //addPositional("input file", "Input file name", true);
    addFlag("-a", NULL, NULL, "test help", false, false);
    addFlag(NULL, "--b", NULL, "NULL", true, false);
    addFlag("-c", "--c", NULL, NULL, false, true);
    addFlag("-d", NULL, NULL, "1234", false, true);
    addFlag(NULL, "--e", NULL, "soup", true, true);

    addPositional("pos 1", "help text", false);
    addPositional("pos 2", "more help text", true);

    addCommand("comm1 ", "comm help", false, 1);
    addCommand("comm2 ", "more help", true, 2);

    parse(argc, argv);
    argUsage();
    return 0;
}
