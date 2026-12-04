#ifndef DEV_ECODES_H
#define DEV_ECODES_H

enum ecode {
    ECODE_OK                = 0,
    ECODE_UNKNOWN_CMD       = 1,
    ECODE_INPUT_REQUIRED    = 2,
    ECODE_UNDEFINED_TERM    = 3,
    ECODE_UNCLOSED_BACKTICK = 4,
    ECODE_UNKNOWN_ARG       = 5,
    ECODE_TOO_MANY_ARGS     = 6,
    ECODE_UNEXPECTED_ARG    = 7
};

struct ecode_entry {
    int code;
    const char *name;
    const char *message;
};

extern const struct ecode_entry ecode_list[];
extern const int ecode_list_count;

const struct ecode_entry *ecode_get(int code);

#endif