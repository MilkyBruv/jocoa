#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <stdbool.h>
#include "./../macros/macros.h"
#include "./../log/logger.h"
#include "./../utils/str_utils.h"

#if defined(OS_WINDOWS)
    #include <Windows.h>
#elif defined(OS_UNIX)
    // unix get current dir somehow
#endif

/// @brief Creates the specified directory split by `/` or `\`
/// @param path The path to create
void create_directory(char path[]);

/// @brief Clears the specified directory of all files and folders
/// @param path The path to clear
void clear_directory(char path[]);

void get_current_directory(char* dir);

// void remove(char* path);
void create_file(char path[]);
void writeFile(char* path, char* contents);
bool exists(char* path);
char* standardise_path(char path[]);
void localisePath(char* path);
void simplifyPath(char* path);
char* simplifyPathNew(char* path);
void searchForFiles(char* path, char* filetype, char* jsonArray[]);
char* getSystemUser();

#endif