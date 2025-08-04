#include "stacktrace.h"

#include <iostream>
#include <signal.h>  // ::signal, ::raise

#ifdef __linux__
#include <boost/stacktrace.hpp>
namespace {
void SignalHandler(int signum) {
  ::signal(signum, SIG_DFL);
  ::std::cerr << "Program has crashed. Stack trace:\n"
              << boost::stacktrace::stacktrace() << '\n';
  ::exit(1);
}
}  // namespace

void SetupStackTrace() {
  ::signal(SIGSEGV, &SignalHandler);
  ::signal(SIGABRT, &SignalHandler);
}

#else
void SetupStackTrace() {
}

#endif
