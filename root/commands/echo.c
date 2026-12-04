#include "root/commands/orc.h"
#include "root/commands/echo/echo.h"

void cmd_echo(const char *args) {
    echo_run(args);
}