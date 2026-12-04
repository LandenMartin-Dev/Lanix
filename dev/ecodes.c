#include "dev/ecodes.h"

const struct ecode_entry ecode_list[] = {
    { ECODE_OK,                "ECODE_OK",                "No error"              },
    { ECODE_UNKNOWN_CMD,       "ECODE_UNKNOWN_CMD",       "Unknown command"       },
    { ECODE_INPUT_REQUIRED,    "ECODE_INPUT_REQUIRED",    "Input required"        },
    { ECODE_UNDEFINED_TERM,    "ECODE_UNDEFINED_TERM",    "Undefined term"        },
    { ECODE_UNCLOSED_BACKTICK, "ECODE_UNCLOSED_BACKTICK", "Unclosed backtick"     },
    { ECODE_UNKNOWN_ARG,       "ECODE_UNKNOWN_ARG",       "Unknown arg"           },
    { ECODE_TOO_MANY_ARGS,     "ECODE_TOO_MANY_ARGS",     "Too many arguments"    },
    { ECODE_UNEXPECTED_ARG,    "ECODE_UNEXPECTED_ARG",    "Unexpected argument"   },
};

const int ecode_list_count = (int)(sizeof(ecode_list) / sizeof(ecode_list[0]));

const struct ecode_entry *ecode_get(int code) {
    for (int i = 0; i < ecode_list_count; i++) {
        if (ecode_list[i].code == code) {
            return &ecode_list[i];
        }
    }
    return 0;
}