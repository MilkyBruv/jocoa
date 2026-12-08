#ifndef MACROS_H
#define MACROS_H

#define JOCOA_MAX_PATH 4096

#if defined(_WIN32) || defined(_WIN64)
    #define JOCOA_OS_CP_SEP ';'
    #define JOCOA_OS_CP_SEP_STR ";"
    #define JOCOA_OS_SEP '\\'
    #define JOCOA_OS_SEP_STR "\\"
    #define OS_WINDOWS
    #include <Windows.h>
    #include <Lmcons.h>
#elif defined(__linux__) || defined(_APPLE__) || defined(__unix__)
    #define JOCOA_OS_CP_SEP ':'
    #define JOCOA_OS_CP_SEP_STR ":"
    #define JOCOA_OS_SEP '/'
    #define JOCOA_OS_SEP_STR "/"
    #define OS_UNIX
    #include <sys/stat.h>
    #include <sys/types.h>
    #include <unistd.h>
#endif

#define JOCOA_VERSION "v0.3.0"
#define JOCOA_MAX_PATH 512
#define JOCOA_MAX_SPLIT 32
#define JOCOA_COMMAND_ARGS int argc, const char* argv[]
#define JOCOA_TOTAL_COMMANDS 10
#define JOCOA_TOTAL_COMMAND_ALIASES 5
#define JOCOA_COMMAND_SIZE 16

#endif