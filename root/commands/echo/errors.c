#include "root/commands/orc.h"
#include "root/commands/echo/echo.h"

void echo_error(int code, const char *detail) {
    const struct ecode_entry *entry = ecode_get(code);
    const char *msg = (entry != 0) ? entry->message : "Unknown echo error";

    cmd_print_error(msg, detail);
}