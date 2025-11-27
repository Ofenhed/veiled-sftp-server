#include <stdio.h>
#include <unistd.h>

static const char PLEDGE[] = "stdio rpath dpath exec error proc";

#ifndef MAKE_HIDDEN_PATHS
#define MAKE_HIDDEN_PATHS
#endif

static const char *HIDDEN_PATHS[] = {MAKE_HIDDEN_PATHS};
#define ARR_LEN(x) (sizeof(x) > 0 ? sizeof(x) / sizeof(x[0]) : 0)

int main(int argc, char *argv[]) {
  unveil("/", "rx");
  unveil("/etc/if", "");
  unveil("/etc/master.passwd", "");
  unveil("/tmp", "");
  unveil("/var/run", "");
  unveil("/var/tmp", "");
  for (int i = 0; i < ARR_LEN(HIDDEN_PATHS); ++i) {
    unveil(HIDDEN_PATHS[i], "");
  }
  pledge(PLEDGE, PLEDGE);
  return execv("/usr/libexec/sftp-server", argv);
}
