#include "jocoa.h"

void init(JOCOA_COMMAND_ARGS)
{
    printf("this is a test!!\n");
}

void help(JOCOA_COMMAND_ARGS)
{
    printf( 
    "\033[39m"
    "\033[39m       ++ \033[31m #######  \033[39m +++++++   +++++++     +++   \n"
    "\033[39m       ++ \033[31m##     ## \033[39m++     ++ ++     ++   ++ ++  \n"
    "\033[39m++     ++ \033[31m## ### ## \033[39m++        ++     ++  ++   ++ \n"
    "\033[39m++     ++ \033[31m##     ## \033[39m++     ++ ++     ++ +++++++++\n"
    "\033[39m +++++++  \033[31m #######  \033[39m +++++++   +++++++  ++     ++\n"
    "\033[36m%s\033[31m\n"
    "\033[36mgithub.com/MilkyBruv 2026\033[39m\n"
    "\033[39mCommands:\n"

    "\thelp - Displays this command\n"

    "\tnew - Creates new Jocoa project\n"

    "\tinfo - Displays current project information\n"

    "\trun - Compiles and executes current project\n"
    "\t\t\033[36m-no-search\033[39m - Compiles and executes without searching for new source files or dependencies\n"

    "\tbuild - Compiles current project as .jar\n"
    "\t\t\033[36m-no-search\033[39m - Compiles without searching for new source files or dependencies\n"
    "\t\t\033[36m-fat\033[39m - Compiles project and all dependencies into one .jar\n"

    "\tsearch - Searches for new source files or dependencies, and appends them to jocoa.ini\n"

    "\tclean - Cleans current project of compilation files", JOCOA_VERSION);
}

void info(JOCOA_COMMAND_ARGS)
{
    
}

void new(JOCOA_COMMAND_ARGS)
{
    char in_name[64] = {'\0'};
    char package[128] = {'\0'};
    char type_str[12] = {'\0'};
    char default_package[UNLEN + 1] = {'\0'};
    char package_path[UNLEN + 1] = {'\0'};
    char user[UNLEN + 1] = {'\0'};
    get_system_user(user);

    printf("Enter options for new project (options marked with * are required)\n");

    // Project name
    printf("*Project Name: ");
    fgets(in_name, sizeof(in_name), stdin);
    char final_name[64] = {'\0'};
    strncpy(final_name, in_name, strlen(in_name) - 1);
    str_remove_char(final_name, ' ', 0);

    char lower_name[64] = {'\0'};
    strcpy(lower_name, final_name);
    strlwr(lower_name);

    sprintf(default_package, "net.%s.%s", strlwr(user), lower_name);
    
    // Project type
    printf("Project Type - (r)unnable/(l)ibrary, leave blank for default (runnable): ");
    fgets(type_str, sizeof(type_str), stdin);
    if (strcmp(type_str, "\n") == 0) { strcpy(type_str, "runnable"); }
    else if (type_str[0] == 'r') { strcpy(type_str, "runnable"); }
    else if (type_str[0] == 'l') { strcpy(type_str, "library"); }

    // Project package
    printf("Package Name, leave blank for default (%s): ", default_package);
    fgets(package, 128, stdin);
    if (strcmp(package, "\n") == 0) { strcpy(package, default_package); }
    strcpy(package_path, package);
    str_replace_char(package_path, '.', '/', 0);

    char src_dir[UNLEN + 1] = {'\0'};
    char lib_dir[UNLEN + 1] = {'\0'};
    char res_dir[UNLEN + 1] = {'\0'};
    char bin_dir[UNLEN + 1] = {'\0'};
    char java_dir[UNLEN + 1] = {'\0'};
    char ini_dir[UNLEN + 1] = {'\0'};
    char java_contents[UNLEN + 1] = {'\0'};
    char ini_contents[UNLEN + 1] = {'\0'};

    sprintf(src_dir, "./%s/src/%s", final_name, package_path); puts(src_dir);
    sprintf(lib_dir, "./%s/lib/natives", final_name); puts(lib_dir);
    sprintf(res_dir, "./%s/res", final_name); puts(res_dir);
    sprintf(bin_dir, "./%s/bin", final_name); puts(bin_dir);
    sprintf(java_dir, "./%s", src_dir); puts(java_dir);
    sprintf(ini_dir, "./%s/jocoa.ini", final_name); puts(ini_dir);
    sprintf(ini_contents, "[project]\nname=%s\ntype=%s\npackage=%s\n\n\
[sources]\nfolder=./src\n\n\
[dependencies]\njars=./lib\nnatives=./lib/natives\n\n\
[exclude]\n", final_name, type_str, package);

    if (type_str[0] == 'r') // Runnable
    {
        strcat(java_dir, "/main/Main.java");
        sprintf(java_contents, "package %s.main;\n\npublic class Main {\n\tpublic static void main(String[] args) {\n\t\tSystem.out.println(\"Hello, World!\");\n\t}\n}", package);
        puts(java_dir);
    }
    else if (type_str[0] == 'l') // Library
    {
        strcat(java_dir, "/library/Library.java");\
        sprintf(java_contents, "package %s.library;\n\npublic class Library {\n\tpublic static void hello() {\n\t\tSystem.out.println(\"Hello, World!\");\n\t}\n}", package);
    }

    create_directory(src_dir);
    create_directory(lib_dir);
    create_directory(res_dir);
    create_directory(bin_dir);
    write_file(java_dir, java_contents);
    write_file(ini_dir, ini_contents);
}

void search(JOCOA_COMMAND_ARGS)
{
    FILE* file;

    if (ini_openread("./jocoa.ini", &file))
    {
        char name[UNLEN + 1] = {'\0'};
        char type[12] = {'\0'};
        char package[UNLEN + 1] = {'\0'};
        char src_dir[UNLEN + 1] = {'\0'};
        char jars_dir[UNLEN + 1] = {'\0'};
        char natives_dir[UNLEN + 1] = {'\0'};

        ini_gets("project", "name", "JOCOA_NONE", name, sizeof(name), "./jocoa.ini"); puts(name);
        ini_gets("project", "type", "JOCOA_NONE", type, sizeof(type), "./jocoa.ini"); puts(type);
        ini_gets("project", "package", "JOCOA_NONE", package, sizeof(package), "./jocoa.ini"); puts(package);
        ini_gets("sources", "folder", "JOCOA_NONE", src_dir, sizeof(src_dir), "./jocoa.ini"); puts(src_dir);
        ini_gets("dependencies", "jars", "JOCOA_NONE", jars_dir, sizeof(jars_dir), "./jocoa.ini"); puts(jars_dir);
        ini_gets("dependencies", "natives", "JOCOA_NONE", natives_dir, sizeof(natives_dir), "./jocoa.ini"); puts(natives_dir);

        ini_close(&file);
    }

}

void run(JOCOA_COMMAND_ARGS)
{
    char* javac;
}

void clean(JOCOA_COMMAND_ARGS)
{
    // 
}

void build(JOCOA_COMMAND_ARGS)
{
    // 
}

void version(JOCOA_COMMAND_ARGS)
{
    printf("Jocoa \033[36m%s\033[39m\n", JOCOA_VERSION);
}