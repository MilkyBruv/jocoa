#include "file_manager.h"

int create_directory(char path[])
{
    char* folders[JOCOA_MAX_PATH];

    // Standardise path for current os
    char* new_path = standardise_path(path);

    // Split folders
    size_t count;
    str_split(new_path, JOCOA_OS_SEP_STR, folders, JOCOA_MAX_PATH, &count);

    int success;
    char log_str[JOCOA_MAX_PATH];
    char current_path[JOCOA_MAX_PATH] = ".";

    // Loop through each folder and create each one
    for (size_t i = 0; i < count; i++)
    {
        success = 0;

        // Skip "../" and "./"
        if (strcmp(folders[i], "..") == 0 || strcmp(folders[i], ".") == 0) { continue; }

        // Append next folder to current_path
        strcat(current_path, JOCOA_OS_SEP_STR);
        strcat(current_path, folders[i]);

        // Create current_path
        #if defined(OS_WINDOWS)
            success = CreateDirectory(current_path, NULL);
        #elif defined(OS_UNIX)
            // returns 0 for pass, -1 for fail, so + 1 is 0 (false) and 1 (true)
            success = (bool) (mkdir(current_path, 0777) + 1);
        #endif

        if (success > 0)
        {
            sprintf(log_str, "Created %s", current_path);
            logger_info(log_str);
        }
        else
        {
            sprintf(log_str, "Failed to create %s", current_path);
            logger_error(log_str);
        }
    }

    return 0;
}

int clear_directory(char path[])
{
    
}

#if defined(OS_WINDOWS)
    void get_current_directory(char* dir)
    {
        DWORD len = GetCurrentDirectoryA((DWORD) JOCOA_MAX_PATH, dir);

        if (len == 0 || len >= JOCOA_MAX_PATH) { printf("idiot\n"); }
    }
#elif defined(OS_UNIX)
    void get_current_directory(char* dir)
    {
        // get dir on unix somehow idk   
    }   
#endif

int create_file(char path[])
{
    char* folders[JOCOA_MAX_PATH];

    // Standardise path for current os
    char* new_path = standardise_path(path);

    char file_path[JOCOA_MAX_PATH];
    sprintf(file_path, ".%c%s", JOCOA_OS_SEP, path);

    // Split folders
    size_t count;
    str_split(new_path, JOCOA_OS_SEP_STR, folders, JOCOA_MAX_PATH, &count);

    char log_str[JOCOA_MAX_PATH];
    char current_path[JOCOA_MAX_PATH] = ".";

    // count - 1 to skip the final file
    for (size_t i = 0; i < count - 1; i++)
    {
        // Skip "../" and "./"
        if (strcmp(folders[i], "..") == 0 || strcmp(folders[i], ".") == 0) { continue; }

        // Append next folder to current_path
        strcat(current_path, JOCOA_OS_SEP_STR);
        strcat(current_path, folders[i]);
    }

    create_directory(current_path);

    FILE* file = fopen(file_path, "a");

    if (file == NULL)
    {
        sprintf(log_str, "Failed to create %s", file_path);
        logger_error(log_str);
        fclose(file);
        return 1;
    }
    else
    {
        sprintf(log_str, "Created %s", file_path);
        logger_info(log_str);
        fclose(file);
        return 0;
    }
}

int write_file(char path[], char contents[])
{
    char log_str[JOCOA_MAX_PATH];

    char* new_path = standardise_path(path);

    char file_path[JOCOA_MAX_PATH];
    sprintf(file_path, ".%c%s", JOCOA_OS_SEP, new_path);

    if (create_file(new_path) == 1)
    {
        sprintf(log_str, "Failed to write to %s", file_path);
        logger_error(log_str);
        return 1;
    }
    else
    {
        FILE* file = fopen(file_path, "w");

        if (file == NULL)
        {
            sprintf(log_str, "Failed to write to %s", file_path);
            logger_error(log_str);
            fclose(file);
            return 1;
        }

        fprintf(file, "%s", contents);
        fclose(file);
        return 0;
    }
}

bool exists(char path[])
{
    // Check if file exists
    FILE* file = fopen(path, "r");
    bool status = file != NULL;
    fclose(file);

    return status;
}

#if defined(OS_WINDOWS)
    int truncate_file(char path[])
    {
        FILE* file = fopen(path, "w");

        if (file == NULL)
        {
            fclose(file);
            return 1;
        }

        fclose(file);
        return 0;
    }
#elif defined(OS_UNIX)
    return str_replace_char(path, '\\', JOCOA_OS_SEP, JOCOA_MAX_PATH);
#endif

char* standardise_path(char path[])
{
    #if defined(OS_WINDOWS)
        return str_replace_char(path, '/', JOCOA_OS_SEP, JOCOA_MAX_PATH);
    #elif defined(OS_UNIX)
        return str_replace_char(path, '\\', JOCOA_OS_SEP, JOCOA_MAX_PATH);
    #endif
}

#if defined(OS_WINDOWS)
    void get_system_user(char user[])
    {
        char buffer[UNLEN + 1];
        DWORD len = UNLEN + 1;
        GetUserName(buffer, &len);
        sprintf(user, "%s", buffer);
    }
#elif defined(OS_UNIX)
    void get_system_user(char user[])
    {
        getlogin_r(user, sizeof(user) / sizeof(char));
    }
#endif
