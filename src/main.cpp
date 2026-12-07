#include "startup_timing.hpp"
#include "launch/main.hpp"

int main(int argc, char** argv) { qsStartupTiming("main"); return qs::launch::main(argc, argv); }
